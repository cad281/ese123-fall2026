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
