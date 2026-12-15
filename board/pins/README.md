# ESE 123 · One pin, one picture

**Interactive page with every diagram:** https://cad281.github.io/ese123-fall2026/board/pins/

Every bit of the project board drawn as its own tiny circuit. The rule: a display light is on only when its **PC bit = 0** (group switch closed) **and** its **PA bit = 0** (light switch closed).

## The one rule: two switches in a row

Every display light sits between two switches. The **PC bit** is the switch for the whole group (a digit, or all of D2–D7). The **PA bit** is the switch for one light. Writing **0** closes a switch. A light is on only when **both** are closed.

- **PC = 0, PA = 0**: Both switches closed → current flows from 5 V through the LED → it lights.
- **PC = 0, PA = 1**: Group switch closed, but this light's own switch is open (PA = 1) → dark.
- **PC = 1, PA = 0**: This light's switch is closed, but the whole group has no power (PC = 1) → dark.
- **PC = 1, PA = 1**: Both open → dark.

## PORTC: one bit = one group switch

Each PORTC bit drives one transistor. 0 = that group gets 5 V.

- **PC5 → USB port power**: Write PC5 = 0 and the transistor turns on, so 5 V reaches USB port power. Write 1 and it is off. 
- **PC4 → digit 1**: Write PC4 = 0 and the transistor turns on, so 5 V reaches digit 1. Write 1 and it is off. The segments still need their PA bits to be 0.
- **PC3 → digit 2**: Write PC3 = 0 and the transistor turns on, so 5 V reaches digit 2. Write 1 and it is off. The segments still need their PA bits to be 0.
- **PC2 → digit 3**: Write PC2 = 0 and the transistor turns on, so 5 V reaches digit 3. Write 1 and it is off. The segments still need their PA bits to be 0.
- **PC1 → digit 4**: Write PC1 = 0 and the transistor turns on, so 5 V reaches digit 4. Write 1 and it is off. The segments still need their PA bits to be 0.
- **PC0 → single LEDs D2–D7**: Write PC0 = 0 and the transistor turns on, so 5 V reaches single LEDs D2–D7. Write 1 and it is off. 

## PORTA: one bit = one light in the group

Each PORTA bit goes through a 220 Ω resistor to one segment of every digit (and one single LED). 0 = that light is allowed to turn on.

- **PA7 → segment e (bottom-left)**: Write PA7 = 0: the bottom-left segment lights on every digit whose PC bit is 0. PA7 has no single LED.
- **PA6 → segment f (top-left)**: Write PA6 = 0: the top-left segment lights on every digit whose PC bit is 0. PA6 has no single LED.
- **PA5 → segment c (bottom-right) + D2**: Write PA5 = 0: the bottom-right segment lights on every digit whose PC bit is 0, and D2 lights if Q5 (PC0) is on.
- **PA4 → segment d (bottom) + D3**: Write PA4 = 0: the bottom segment lights on every digit whose PC bit is 0, and D3 lights if Q5 (PC0) is on.
- **PA3 → segment b (top-right) + D4**: Write PA3 = 0: the top-right segment lights on every digit whose PC bit is 0, and D4 lights if Q5 (PC0) is on.
- **PA2 → segment a (top) + D5**: Write PA2 = 0: the top segment lights on every digit whose PC bit is 0, and D5 lights if Q5 (PC0) is on.
- **PA1 → segment g (middle) + D6**: Write PA1 = 0: the middle segment lights on every digit whose PC bit is 0, and D6 lights if Q5 (PC0) is on.
- **PA0 → segment DP (decimal point) + D7**: Write PA0 = 0: the decimal point segment lights on every digit whose PC bit is 0, and D7 lights if Q5 (PC0) is on.

## Buttons (inputs on PORTE)

Pressed = 0.

- **PE0 ← UP button**: Pressing UP connects PE0 to ground, so PORTE_IN bit 0 reads 0. Not pressed, the internal pull-up makes it 1.
- **PE1 ← OK button**: Pressing OK connects PE1 to ground, so PORTE_IN bit 1 reads 0. Not pressed, the internal pull-up makes it 1.
- **PE2 ← DOWN button**: Pressing DOWN connects PE2 to ground, so PORTE_IN bit 2 reads 0. Not pressed, the internal pull-up makes it 1.

## Other outputs

- **PE3 → alarm LED D9**: The only active-high light: PE3 = 1 pushes current through R16 and D9 to ground.
- **PF6 → buzzer LS1**: Toggle PF6 on and off fast (e.g. every 0.5 ms) and the buzzer makes a tone. Steady 0 or 1 = silence.

## Analog inputs (ADC)

These pins read a voltage, not a 0/1. Pick one with ADC0_MUXPOS.

- **AIN12 ← USB current (op amp U2)**: The shunt R11 turns current into a tiny voltage, U2 multiplies it by 1 + 150k/4.75k = 32.6, the ADC reads it.
- **AIN13 ← AVDD through R6/R7**: Divides ~5 V down to ~3.6 V so it fits under the 4.3 V ADC reference.
- **AIN14 ← CC1 (USB-C)**: Reads ≈ 5 V with nothing, ≈ 0.94 V with a phone (Rd 5.1 kΩ), ≈ 0.2 V with an active cable (Ra 1 kΩ).
- **AIN15 ← CC2 (USB-C)**: Reads ≈ 5 V with nothing, ≈ 0.94 V with a phone (Rd 5.1 kΩ), ≈ 0.2 V with an active cable (Ra 1 kΩ).

## Quiz and practice (answers hidden)

### Quick check

1. PC bit = 0 and PA bit = 1. Does the LED light?
   - A) Yes
   - B) No
   <details><summary>Answer</summary>No: The LED&#x27;s own switch (PA) is open.</details>
2. Which PORTC bit powers digit 4 (rightmost)?
   - A) PC4
   - B) PC1
   - C) PC0
   - D) PC5
   <details><summary>Answer</summary>PC1: dig4en = PC1.</details>
3. Which PORTC bit powers D2–D7?
   - A) PC0 (Q5)
   - B) PC5
   - C) PC4
   - D) PA0
   <details><summary>Answer</summary>PC0 (Q5): dig5en = PC0 = Q5.</details>
4. PA2 = 0 lights which segment?
   - A) a (top)
   - B) b (top-right)
   - C) c
   - D) g (middle)
   <details><summary>Answer</summary>a (top): PA2 → segment a.</details>
5. PA1 = 0 with Q5 on. Which single LED lights?
   - A) D2
   - B) D5
   - C) D6
   - D) D7
   <details><summary>Answer</summary>D6: PA1 → D6.</details>
6. Which PA bits have no single LED?
   - A) PA0, PA1
   - B) PA6, PA7
   - C) PA4, PA5
   - D) All have one
   <details><summary>Answer</summary>PA6, PA7: PA7 (e) and PA6 (f) only drive segments.</details>
7. Which light turns on with a 1 instead of a 0?
   - A) D2
   - B) Segment a
   - C) D9 on PE3
   - D) Digit 1
   <details><summary>Answer</summary>D9 on PE3: D9 goes from PE3 to ground, so a 1 lights it.</details>
8. UP is pressed. PORTE_IN bit 0 is…
   - A) 1
   - B) 0
   <details><summary>Answer</summary>0: Pressed connects PE0 to ground → 0.</details>
9. Which ADC input reads the USB current?
   - A) AIN12
   - B) AIN13
   - C) AIN14
   - D) AIN15
   <details><summary>Answer</summary>AIN12: AIN12 = op amp U2 output.</details>
10. PORTC_OUT = 0b11110111, PORTA_OUT = 0b11111011. What lights?
   - A) Segment a of digit 2
   - B) Segment a of digit 1
   - C) D5
   - D) Nothing
   <details><summary>Answer</summary>Segment a of digit 2: PC3 = 0 → digit 2. PA2 = 0 → segment a.</details>

### A · The two-switch rule

1. `PORTC_OUT = 0b11111110`, `PORTA_OUT = 0b11111110`. What lights?
   - A) D2
   - B) D7
   - C) The decimal point of digit 1
   - D) Nothing
   <details><summary>Answer</summary>D7: PC0 = 0 → Q5 on (single LEDs). PA0 = 0 → D7.</details>
2. `PORTC_OUT = 0b11111111`, `PORTA_OUT = 0b00000000`. What lights?
   - A) Everything
   - B) All of D2–D7
   - C) Nothing
   - D) Only digit 1
   <details><summary>Answer</summary>Nothing: Every PORTC bit is 1, so no group has power. PA = 0 can&#x27;t help.</details>
3. `PORTC_OUT = 0b11111110`, `PORTA_OUT = 0b11000000`. What lights?
   - A) D2 only
   - B) D2–D7 all
   - C) Nothing
   - D) Segments e and f
   <details><summary>Answer</summary>D2–D7 all: Q5 on, PA5…PA0 all 0 → all six single LEDs.</details>
4. `PORTC_OUT = 0b11111110`, `PORTA_OUT = 0b11110101`. Which LEDs light?
   - A) D3 and D5
   - B) D4 and D6
   - C) D2 and D7
   - D) D5 and D7
   <details><summary>Answer</summary>D4 and D6: 0s at bits 3 and 1 → PA3 = D4, PA1 = D6.</details>
5. Which pair of values lights **only D5**?
   - A) PORTC 0b11111110, PORTA 0b11111011
   - B) PORTC 0b11111110, PORTA 0b11011111
   - C) PORTC 0b11111011, PORTA 0b11111110
   - D) PORTC 0b00000001, PORTA 0b00000100
   <details><summary>Answer</summary>PORTC 0b11111110, PORTA 0b11111011: D5 is PA2, so PA bit 2 = 0, and Q5 needs PC0 = 0.</details>
6. `PORTC_OUT = 0b11101110`, `PORTA_OUT = 0b11011111`. What lights?
   - A) Only D2
   - B) Only segment c of digit 1
   - C) Segment c of digit 1 AND D2
   - D) Nothing
   <details><summary>Answer</summary>Segment c of digit 1 AND D2: Two groups are on (digit 1 via PC4, singles via PC0). PA5 feeds segment c and D2, so both light.</details>

### B · Reading the display

1. `PORTC_OUT = 0b11101111`, `PORTA_OUT = 0b10010101`. What does the display show?
   - A) 7 on digit 1
   - B) 4 on digit 1
   - C) 4 on digit 4
   - D) 1 on digit 1
   <details><summary>Answer</summary>4 on digit 1: PC4 → digit 1. 0s at bits 6, 5, 3, 1 → f, c, b, g → “4”.</details>
2. `PORTC_OUT = 0b11111101`, `PORTA_OUT = 0b00000011`. What shows?
   - A) 0 on digit 4
   - B) 8 on digit 4
   - C) 0 on digit 1
   - D) 8 on digit 2
   <details><summary>Answer</summary>0 on digit 4: PC1 → digit 4. a–f on, g and DP off → “0”.</details>
3. To show “−” (just the middle bar) on digit 3, write…
   - A) PORTC 0b11111011, PORTA 0b11111101
   - B) PORTC 0b11110111, PORTA 0b11111101
   - C) PORTC 0b11111011, PORTA 0b11111110
   - D) PORTC 0b00000100, PORTA 0b00000010
   <details><summary>Answer</summary>PORTC 0b11111011, PORTA 0b11111101: Digit 3 = PC2 → bit 2 = 0. Middle bar g = PA1 → bit 1 = 0.</details>
4. Digit 2 is on and `PORTA_OUT = 0b11111110`. What do you see?
   - A) The number 1
   - B) Only the decimal point of digit 2
   - C) Segment a
   - D) Nothing
   <details><summary>Answer</summary>Only the decimal point of digit 2: Only PA0 = 0 → DP.</details>
5. `PORTA_OUT = 0b00101111` on one digit. Which letter?
   - A) E
   - B) L
   - C) H
   - D) C
   <details><summary>Answer</summary>L: 0s at bits 7, 6, 4 → e, f, d: the left side and the bottom → “L”.</details>
6. `PORTA_OUT = 0b11101111`. What shows?
   - A) −
   - B) _ (underscore)
   - C) 1
   - D) Nothing
   <details><summary>Answer</summary>_ (underscore): Only PA4 = segment d (bottom) → “_”. functions.h uses this for undefined characters.</details>
7. `PORTC_OUT = 0b11100001`, `PORTA_OUT = 0b11010011`. What shows?
   - A) 7 on digit 1 only
   - B) 7 on all four digits
   - C) Nothing
   - D) 1 on all four digits
   <details><summary>Answer</summary>7 on all four digits: PC4–PC1 are all 0 → all four digits on, and they share PORTA (“7” = a, b, c).</details>
8. Why does the code switch on only one digit at a time and cycle fast?
   - A) To save flash memory
   - B) All digits share the PA lines, so they'd all show the same pattern
   - C) The transistors overheat
   - D) The ADC needs it
   <details><summary>Answer</summary>All digits share the PA lines, so they&#x27;d all show the same pattern: That&#x27;s multiplexing: one digit at a time, faster than the eye can see.</details>

### C · Write the code

1. Light **D2 and D7 only**.
   - A) PORTC 0b11111110, PORTA 0b11011110
   - B) PORTC 0b11111110, PORTA 0b00100001
   - C) PORTC 0b11011110, PORTA 0b11011110
   - D) PORTC 0b11111111, PORTA 0b11011110
   <details><summary>Answer</summary>PORTC 0b11111110, PORTA 0b11011110: Q5 on (PC0 = 0). PA5 and PA0 = 0, the rest 1.</details>
2. Turn the USB port on and keep the whole display off.
   - A) PORTC_OUT = 0b11011111
   - B) PORTC_OUT = 0b00100000
   - C) PORTC_OUT = 0b11111111
   - D) PORTA_OUT = 0b11011111
   <details><summary>Answer</summary>PORTC_OUT = 0b11011111: Only PC5 = 0.</details>
3. What does `PORTC_OUT &= ~0b00000001;` do?
   - A) Turns Q5 off
   - B) Turns Q5 on and leaves the other bits alone
   - C) Turns every digit on
   - D) Nothing
   <details><summary>Answer</summary>Turns Q5 on and leaves the other bits alone: &amp;= ~mask clears that bit (to 0). PNP on.</details>
4. What does `PORTA_OUT |= 0b00100000;` do?
   - A) Turns D2 / segment c on
   - B) Turns D2 / segment c off
   - C) Turns the USB port off
   - D) Toggles PA5
   <details><summary>Answer</summary>Turns D2 / segment c off: |= sets bit 5 to 1, and a 1 on PA turns that light off.</details>
5. Turn the alarm LED D9 on.
   - A) PORTE_OUT &= ~0b00001000;
   - B) PORTE_OUT |= 0b00001000;
   - C) PORTA_OUT = 0b11110111;
   - D) PORTC_OUT = 0b11110111;
   <details><summary>Answer</summary>PORTE_OUT |= 0b00001000;: D9 is active-high on PE3: set bit 3 to 1.</details>
6. What does `PORTE_OUT ^= 0b00001000;` do?
   - A) Sets PE3
   - B) Clears PE3
   - C) Flips PE3 each time (blinks D9)
   - D) Reads the buttons
   <details><summary>Answer</summary>Flips PE3 each time (blinks D9): XOR with 1 flips that bit. Lab 12 uses this to time the loop.</details>

### D · Buttons

1. `PORTE_IN & 0b111` = `0b110`. Which button is pressed?
   - A) UP
   - B) OK
   - C) DOWN
   - D) None
   <details><summary>Answer</summary>UP: Bit 0 = 0 → PE0 → UP.</details>
2. `PORTE_IN & 0b111` = `0b000`. Which buttons are pressed?
   - A) None
   - B) All three
   - C) Only DOWN
   - D) Only UP
   <details><summary>Answer</summary>All three: Every bit is 0, so all three pull their pins to ground.</details>
3. Which test is true only when OK is pressed?
   - A) if (PORTE_IN & 0b010)
   - B) if (!(PORTE_IN & 0b010))
   - C) if (PORTE_IN | 0b010)
   - D) if (PORTE_IN == 0b010)
   <details><summary>Answer</summary>if (!(PORTE_IN &amp; 0b010)): Pressed → bit 1 = 0 → (PORTE_IN &amp; 0b010) is 0 → ! makes it true.</details>
4. `if ((PORTE_IN & 0b111) == 0b011)` is true when…
   - A) UP alone is pressed
   - B) DOWN alone is pressed
   - C) OK and UP are pressed
   - D) Nothing is pressed
   <details><summary>Answer</summary>DOWN alone is pressed: Bit 2 = 0 (DOWN pressed), bits 1 and 0 = 1 (not pressed).</details>

### E · Parts and why

1. Why does a 0 on PC4 turn its 2N3906 on?
   - A) NPN needs a high base
   - B) PNP: the base is pulled more than 0.7 V below the 5 V emitter, so it conducts
   - C) The 1 kΩ makes it on
   - D) It's a MOSFET
   <details><summary>Answer</summary>PNP: the base is pulled more than 0.7 V below the 5 V emitter, so it conducts: PNP: emitter at 5 V, base low → V_EB ≈ 0.7 V → on.</details>
2. PC5 = 1. What happens to the USB port?
   - A) On
   - B) Off: Q6 (p-MOSFET) needs a low gate
   - C) Half power
   - D) It charges faster
   <details><summary>Answer</summary>Off: Q6 (p-MOSFET) needs a low gate: p-MOSFET gate = source → off.</details>
3. Segment current: 5 V, transistor drop 0.2 V, LED drop 1.8 V, 220 Ω. Answer in mA.
   <details><summary>Answer</summary>13.6 mA: (5 − 0.2 − 1.8)/220 = 13.6 mA.</details>
4. RP2 is changed from 220 Ω to 1 kΩ. The segments get…
   - A) Brighter
   - B) Dimmer (less current)
   - C) The same
   - D) Burned out
   <details><summary>Answer</summary>Dimmer (less current): Bigger resistor → smaller current → dimmer.</details>

### F · Analog: CC, ADC and the op amp

1. CC1 = 0.95 V, CC2 = 4.97 V. What does the program decide?
   - A) Nothing connected
   - B) Device on CC1: turn the port on
   - C) Active cable only
   - D) Error
   <details><summary>Answer</summary>Device on CC1: turn the port on: 0.95 V is inside 0.7–1.31 V.</details>
2. A CC line reads ADC code 224. What voltage is that? (Vref 4.3 V, 10-bit) Answer in V.
   <details><summary>Answer</summary>0.942 V: 224/1023 × 4.3 = 0.942 V.</details>
3. The op amp output is 2.0 V. What is the USB current? Answer in A.
   <details><summary>Answer</summary>0.877 A: I = 2.0/(0.07 × 32.58) = 2.0/2.28 = 0.877 A.</details>
4. AIN13 reads code 854. What is AVDD? Answer in V.
   <details><summary>Answer</summary>5.00 V: 854/1023 × 4.3 = 3.590 V at the divider → × 209/150 = 5.00 V.</details>
5. If R12 were 300 kΩ instead of 150 kΩ (R13 still 4.75 kΩ), what would the gain be?
   <details><summary>Answer</summary>64.16: 1 + 300/4.75 = 64.16. Bigger feedback resistor → more gain.</details>
6. `ADC0_MUXPOS = 0b00001111;` measures…
   - A) USB current
   - B) AVDD
   - C) CC1
   - D) CC2
   <details><summary>Answer</summary>CC2: 0b1111 = 15 → AIN15 = CC2.</details>
