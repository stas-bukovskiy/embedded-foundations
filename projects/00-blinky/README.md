# 00 — Blinky (Nucleo + ESP32)

Phase 0 milestone. Proves the toolchain works on both boards.

## Goals
- [ ] `nucleo-cubeide/` — CubeIDE project, HAL, LD2 (PA5) blinks at 1 Hz
- [x] `g474-hal/` — WeAct STM32G474CBT6 (stand-in for the Nucleo): CubeMX → CubeIDE build, flashed over SWD with OpenOCD + ST-LINK; PA8 LED, own blink pattern (2026-11-18)
- [x] `esp32-platformio/` — PlatformIO + ESP-IDF (C): GPIO 4 toggles at 1 Hz (checked with the multimeter) + log line per toggle (2026-11-10)
- [ ] ESP32 bonus: on-board RGB LED (WS2812, needs the `led_strip` component)
- [ ] Step through the Nucleo blink with a breakpoint; watch `GPIOA->ODR` change in the debugger
- [ ] Serial "hello" at 115200 on both boards, read with `picocom`

## Layout
```
00-blinky/
├── nucleo-cubeide/      ← create from CubeIDE: File → New → STM32 Project, board NUCLEO-F446RE
├── esp32-platformio/    ← `pio project init --board <your ESP32-S3 board id>`
└── media/
```

## Build and flash the G474
Since 2026-12-03 **ST-LINK Server is installed**: CubeIDE ▶ Run / 🐞 Debug flash directly. The terminal way below still works without it.

1. Build in CubeIDE with the **hammer** (Build works; only ▶ Run / Debug needs ST-LINK Server). Check the Console ends with `Build Finished. 0 errors`.
2. Flash from the terminal with Homebrew OpenOCD (close CubeIDE's debug sessions first; one program per ST-LINK):
```bash
cd ~/embedded/embedded-foundations/projects/00-blinky/g474-hal && openocd -f interface/stlink.cfg -f target/stm32g4x.cfg -c "program Debug/g474-hal.elf verify reset exit"
```
Success = `** Programming Finished **` + `** Verified OK **`, then the board resets and runs.

## Dev log
- 2026-11-10 — ESP32-S3 (N16R8 clone): first firmware written by hand in ESP-IDF C. GPIO 4 toggles every 1 s, ESP_LOGI per toggle. Build SUCCESS (RAM 4.7 %, flash 16.6 %), upload OK, pin seen blinking. Lessons: no `;` after `#include`; flashing works on both USB-C ports, but logs are reliable on the UART port (the native port showed as "USB JTAG_serial debug unit"). Open: sdkconfig flash size says 2 MB (board has 16 MB). 
- 2026-11-15 — ESP32-S3 GPIO 4 → 2 × 220 Ω in series (measured 223 Ω each, 446 Ω total) → red LED → GND on a breadboard. Board headers not soldered yet: press-fit on a loose header strip. Measured with the LED on: V_R1 = V_R2 = 0.66 V, V_LED = 1.9 V, V_pin = 3.3 V → I = 0.66 V / 223 Ω = 2.96 mA (calculated 2.95 mA). KVL sum 3.22 V vs 3.3 V (meter resolution, blink timing, contacts).
- 2026-11-18 — STM32: the "Black Pill" turned out to be a **WeAct STM32G474CBT6** board (chip marking; the plan said F411). CubeIDE 2.3.0 has no built-in CubeMX → standalone STM32CubeMX: part STM32G474CBT6TR, PA8 = GPIO_Output, SYS Debug = Serial Wire, toolchain STM32CubeIDE → `g474-hal/`. Build: text 5780 / data 12 / bss 1572 B. CubeIDE ▶ needs ST-LINK Server (not installed) → flashed from the terminal: `openocd -f interface/stlink.cfg -f target/stm32g4x.cfg -c "program Debug/g474-hal.elf verify reset exit"` → Verified OK. Factory demo also blinked, so the code was changed (3 s RESET, then 50 ms toggle) to prove it's ours. SWD header on board #1 soldered pins-down.
- 2026-12-01 — G474 **raw-register blinky**: `MX_GPIO_Init()` commented out, PA8 driven only by `RCC->AHB2ENR |=` (GPIOAEN) + dummy read, `GPIOA->MODER` clear/set in one write (bits 17:16 = `01`), `GPIOA->BSRR` bit 8 / bit 24 + `HAL_Delay(500)`. v1 had `&&` instead of `&` (PA8 ended as input), off on bit 16 (= PA0) and no second delay. Built in CubeIDE, flashed with Homebrew OpenOCD from the terminal (ST-LINK Server still missing) → blinks (500 ms on / 100 ms off). Break-it: no clock → LED off; MODER `|=` without clear → LED off (stays analog `11`).
- 2026-12-03 — **Key on PC13 → LED on PA8** (HAL, stage A). Schematic: `PC13 ─ R4 330 Ω ─ KEY ─ 3.3V`, no pull resistor on the board (R4 is a series resistor) → released PC13 floats (multimeter showed 0 V only because of its own ~10 MΩ input). CubeMX: PC13 input with **Pull-down**. Loop: `HAL_GPIO_ReadPin` → `HAL_GPIO_WritePin`, no delay. Works. ST-LINK Server installed → flashed with CubeIDE ▶ Run.
- 2026-12-03 — Same, **raw registers** (stages B + C): `MX_GPIO_Init()` commented out; init = `AHB2ENR` A + C + read-back, PA8 `MODER` 17:16 = `01`, PC13 `MODER` 27:26 = `00`, `PUPDR` 27:26 = `10`; loop = `(GPIOC->IDR >> 13) & 1u` → `GPIOA->BSRR` bit 8 / 24. Works. Bugs on the way: unmasked `IDR >> 13` (PC14 / PC15 leak in), port D clock bit instead of C, `MODER` / `PUPDR` shifted by pin instead of 2 × pin.
