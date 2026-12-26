# 01 — Light sensor controls LED

Phase 1 milestone. Photoresistor in a voltage divider → ADC → LED on/off (later: brightness).

## Goals
- [x] Calculate divider values; write the math here (2026-12-04; LED = on-board PA8, no extra resistor)
- [x] Measure voltages with the multimeter before connecting the MCU; table below (2026-12-04)
- [~] Read ADC, raw + millivolts — done in the debugger (Live Expressions, 2026-12-06); UART print still open
- [x] Threshold with hysteresis so the LED doesn't flicker (800 / 1000 mV, 2026-12-06)

## Measurements
| Condition | R_LDR (Ω mode, out of circuit) | V_out predicted | Divider voltage (multimeter) | ADC raw | ADC → mV |
| --- | --- | --- | --- | --- | --- |
| Dark (12-06: covered by hand) | 17 MΩ | 0.02 V | | 295 | 237 mV |
| Room light | 64 kΩ | 2.01 V | 1.70 V (→ R_LDR ≈ 94 kΩ at that moment) | 3070 (12-06, brighter room) | 2473 mV |
| Phone torch (5 cm) | 2.9 kΩ | 3.21 V | 3.07 V (→ R_LDR ≈ 7.5 kΩ) | 4000 | 3223 mV |

Divider: 3V3 ─ LDR ─ ● ─ R = 100 kΩ ─ GND (LDR on top → brighter = higher V). Predicted with V_out = 3.3 × R / (R_LDR + R).

## Dev log
- 2026-12-04 — LDR measured out of circuit (Ω): dark 17 MΩ, room 64 kΩ, torch 2.9 kΩ. Fixed R = 100 kΩ (measured 98 kΩ), LDR on top. 3V3 from the G474 board = 3.3 V. V_out: room 1.70 V (pred. 2.01), torch 3.07 V (pred. 3.21). Room −15 %: back-calculated R_LDR ≈ 94 kΩ → less light at that moment (shadow / position), not a circuit error. Dark (covered) still to measure. Next: V_out → ADC pin.
- 2026-12-06 — **Milestone**: ● → PA0 = ADC1_IN1 (CubeMX: single-ended, 12-bit, sync clock /4 = 4 MHz, 640.5 cycles because the divider is ~40–100 kΩ). HAL: calibration once, then start → poll (10 ms) → read; mV = raw × 3300 / 4095. Live Expressions: covered 295 / 237 mV · room 3070 / 2473 mV · torch 4000 / 3223 mV; multimeter 3.21 V vs 3225 mV (15 mV). LED on PA8: on below 800 mV, off above 1000 mV → switches once, no flicker. Code lives in `projects/00-blinky/g474-hal` for now.
