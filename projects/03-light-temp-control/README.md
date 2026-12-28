# 03 — Light and temperature control

Phase 3 milestone. Sensors in (photoresistor, DS18B20), PWM out (LED / fan / servo), filtered readings over UART.

## Goals
- [ ] ADC sampling with a timer trigger; moving-average and IIR filter, compare on a plot
- [ ] PWM output; verify duty and frequency on the oscilloscope (screenshot)
- [ ] Servo position from the potentiometer
- [ ] DC motor through TB6612FNG; encoder in timer encoder mode
- [ ] CSV over UART → plot with a small Python script in `tools/`

## What went wrong and how I debugged it
- **The filter's window was far too short.** The code compiled, the unit tests passed and the numbers looked normal. The read task never updated `last_read`, so the ADC ran in every loop and the 8 readings covered well under 1 ms instead of 400 ms. Found in a code review. Fix: `last_read = now;` as the first line of the task.

## Dev log
- 2026-12-27 — `g474-uart`: the potentiometer value goes over USART1 to the terminal on the Mac.
- 2026-12-28 — Photoresistor instead of the potentiometer. Moving average of 8 readings, one every 50 ms (`libs/filter`, unit-tested on the Mac). The terminal shows raw and filtered values; after a jump the filtered value needs 4–5 lines (about 0.4 s). 
