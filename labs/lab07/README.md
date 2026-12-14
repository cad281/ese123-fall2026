# Lab 7 – Assembly language & buzzer

![Buzzer square wave, 430.20 Hz](scope_buzzer_square_430Hz.png)

**Finding the CPU clock from the buzzer frequency**

The delay loop takes **7656 clock cycles per wave**. The scope shows **430.20 waves/s**, so

clock = 7656 cycles/wave × 430.2 waves/s = **3,293,611 cycles/s ≈ 3.29 MHz** (the 3.33 MHz default clock: 20 MHz ÷ 6).

![Second capture, 549.9 kHz](scope_549kHz.png)

Original notes: [Lab07_notes.docx](Lab07_notes.docx)
