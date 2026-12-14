# ESE 123 Labs 7–11: my code and notes

All C programs target the ATmega4809 project board (MPLAB X, XC8). Most `#include "function.h"`, which provides `setup()`, `display_digit()`, `disp_float()`, `display_hex()` and `measure_AVDD()`.

| Lab | Topic | Files |
|---|---|---|
| 7 | Assembly language & buzzer | [README with clock calculation](lab07/README.md), scope captures, [notes](lab07/Lab07_notes.docx) |
| 8 | C, ports & Morse code | [lab08_morse_sos.c](lab08/lab08_morse_sos.c): blinks SOS (dot = 200 ms, dash = 3 dits) |
| 9 | Stopwatch, timer & RTC | [lab09_prelab.c](lab09/lab09_prelab.c), [lab09_timer.c](lab09/lab09_timer.c), [lab09_stopwatch.c](lab09/lab09_stopwatch.c), [function.h](lab09/function.h) |
| 10 | Real-time clock | [lab10_prelab.c](lab10/lab10_prelab.c), [24-hour clock](lab10/lab10_clock_24hr.c), [12-hour clock](lab10/lab10_clock_12hr.c), [12-hour clock, fast 1 s = 1 min test](lab10/lab10_clock_12hr_fast.c), [flowchart 2: set hour with buttons](lab10/lab10_flowchart2_set_hour.c), [flowchart 3: set hour and minute](lab10/lab10_flowchart3_set_hour_min.c) |
| 11 | ADC: AVDD & current | [lab11_measure_avdd_current.c](lab11/lab11_measure_avdd_current.c), [lab11_battery_discharge_end.c](lab11/lab11_battery_discharge_end.c): runs until current < 80 % of start, then shows "End", [function.h](lab11/function.h) |
| 12 | USB-C charger | No code yet. See practice questions 7, 8, 10, 23 and 32 in [../practice](../practice/) |

All source in one document: [Lab_7-11_C_Source_Code.docx](Lab_7-11_C_Source_Code.docx)

## Key ideas
- **RTC:** `RTC_CLKSEL = 0b10` selects the 32.768 kHz crystal. `RTC_PER = 59` makes the counter wrap every 60 ticks. `RTC_CTRLA = 0b11111001` uses a 32768 prescale (1 tick = 1 s), and `0b10100001` uses a 16 prescale for a fast test. Poll `RTC_INTFLAGS & 1` for overflow and clear it by writing 1.
- **Buttons:** PE0 = UP, PE1 = OK, PE2 = DOWN. They are active-low, so a button is pressed when `(PORTE_IN & mask) == 0`.
- **ADC:** `ADC0_MUXPOS` selects the input (AIN13 = AVDD divider), `ADC0_COMMAND = 1` starts a conversion, and `while (ADC0_COMMAND) {}` waits for it. V = 4.3·RES/(1023·64) because 64 samples are accumulated.
