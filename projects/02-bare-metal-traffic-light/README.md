# 02 — Traffic light on STM32G474

A traffic light with a pedestrian button, written as a non-blocking state machine with no `HAL_Delay`. The LEDs, the button interrupt and the PWM are set up through registers. It builds with CMake and GCC, without an IDE.

A potentiometer also sets the brightness of the on-board LED. It runs in the same loop, to show that the loop can do two jobs at once.

## Hardware
| Part | Notes |
| --- | --- |
| WeAct STM32G474CBT6 core board | Cortex-M4F at 170 MHz, 128 KB flash |
| WeAct ST-LINK V2.1 | flashing and debugging over SWD |
| 3 LEDs: green, yellow, red | on a breadboard |
| Resistors: 220 Ω (green), 2 × 330 Ω (yellow, red) | chosen for 5 mA or less per LED |
| Potentiometer | brightness control |

## Wiring
```
PB12 ── 220 Ω ── green LED ─── GND
PB13 ── 330 Ω ── yellow LED ── GND
PB14 ── 330 Ω ── red LED ───── GND

3V3 ── potentiometer ── GND
             │
            PA0
```

| MCU pin | Signal | Connected to |
| --- | --- | --- |
| PB12 / PB13 / PB14 | GPIO output, high = on | green / yellow / red LED |
| PC13 | EXTI13, rising edge, pull-down | on-board key, pressed = high |
| PA0 | ADC1_IN1 | potentiometer, middle leg |
| PA8 | TIM1_CH1 (PWM) | on-board LED |
| PA13 / PA14 | SWDIO / SWCLK | ST-LINK |

## Build and flash
Needs `arm-none-eabi-gcc`, CMake 3.22+, Ninja and OpenOCD.

```bash
cd g474-exti
cmake -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
cmake --build build
openocd -f interface/stlink.cfg -f target/stm32g4x.cfg -c "program build/traffic.elf verify reset exit"
```

The project also opens in STM32CubeIDE. Exclude the `build/` folder there (see "What went wrong").

## How it works
```
      5 s           1 s               5 s           2 s
┌──▶ RED ──▶ RED + YELLOW ──▶ GREEN ──▶ YELLOW ──┐
│                               (2 s if a        │
│                                button request   │
│                                is waiting)     │
└────────────────────────────────────────────────┘
```

- **Non-blocking loop.** The loop compares `now - state_start` with the length of the current state. Unsigned subtraction stays correct when the millisecond counter wraps around.
- **Button.** A press is remembered in every state. It shortens GREEN, but GREEN always lasts at least 2 s. The request is cleared when GREEN ends.
- **Short interrupt handler.** The handler clears the interrupt flag, filters out contact bounce and sets `pedestrian_request`. The main loop makes all decisions and is the only code that switches the traffic LEDs.
- **One write per state change.** Each change is a single write to `GPIOB->BSRR`, so the lights never show a combination that doesn't exist, even for a moment.
- **Brightness.** Every 10 ms the loop reads the ADC (about 15 µs) and updates the duty cycle of TIM1, which runs at 1 kHz.
- **Clock.** The internal 16 MHz oscillator goes through the PLL: 16 ÷ 4 × 85 ÷ 2 = 170 MHz.

Registers are used directly for the traffic LEDs, EXTI, NVIC setup and TIM1. ST's HAL is used for the clock, the ADC, the button's input pin and the millisecond tick.

## Measurements
**Button bounce**, 10 presses each time:

| Debounce window | Presses counted | Why |
| --- | --- | --- |
| none | 23 | the contacts bounce, so one press gives several edges |
| 2 ms | 11 | one bounce lasted longer than the window |
| **20 ms (used)** | 10, 10, 10 | correct in three runs |
| 200 ms, fast presses | 9 | a real press came too early and was ignored |

**Clock change from 16 to 170 MHz:**

| | 16 MHz | 170 MHz |
| --- | --- | --- |
| Loop of 1,000,000 steps | 815 ms | 76 ms |
| SysTick reload value | 15,999 | 169,999 |
| Traffic light timing | 5 / 1 / 5 / 2 s | unchanged |

**ADC range** with the potentiometer turned end to end: 0 to 4091, out of 4095.

Not measured yet: the button bounce and the PWM duty cycle on a logic analyzer.

## What went wrong and how I debugged it
- **The debugger could no longer connect.** ST-LINK was found, but the chip was not. Holding BOOT0 during reset made it connect, so the wiring was fine and the program was the cause. Reading the flash back showed that the code wrote `0xFFFFFFF0` to `GPIOA->AFR[1]`. That register also controls PA13 and PA14, the debug pins. Fix: change only the four bits that belong to PA8.
- **Interrupt storm.** I removed the line that clears the EXTI flag, to see what happens. The counter kept growing after one press, the LED looked half lit, and a breakpoint in the main loop was never reached. The chip went back into the handler forever.
- **`multiple definition of 'main'` in CubeIDE.** The IDE compiles every `.c` file in the project folder, including a test file that CMake creates in `build/`. Fix: exclude `build/` from the IDE build.
- **`undefined reference to HAL_ADC_Init` in CMake.** The IDE finds new source files by itself, but CMake compiles only the files it is given. Fix: add the two HAL ADC files to `CMakeLists.txt`.

## Dev log
- 2026-12-08 — First button interrupt: HAL version, then the same with registers. Without debounce, 10 presses counted as 23.
- 2026-12-10 — Debounce with a 20 ms window: 10 / 10 / 10.
- 2026-12-11 — Non-blocking blink: the interrupt sets a flag, the main loop acts on it.
- 2026-12-14 — Traffic light on the breadboard. Sequence, minimum green time and a press during RED all tested.
- 2026-12-15 — CMake build, flashed with OpenOCD. No IDE needed.
- 2026-12-20 — Clock raised from 16 to 170 MHz. Timing unchanged.
- 2026-12-26 — PWM on the on-board LED with TIM1, then brightness from the potentiometer through the ADC.
- 2026-12-27 — ADC files added to the CMake build: it links again (14,980 bytes of code). This CMake build has not been flashed yet.
