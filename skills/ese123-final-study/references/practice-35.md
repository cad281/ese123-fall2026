# ESE 123 Practice Set: 35 questions with answers

Transcribed from the graded practice set ([original PDF](https://github.com/cad281/ese123-fall2026/blob/main/practice/ESE123_Practice_35Q_with_answers.pdf)). Try each question, then open **Answer**.

| Topic | Questions |
|---|---|
| Microcontroller | 1, 9, 12, 13, 14, 24, 29, 31 |
| Circuits | 2, 3, 4, 5, 19, 20, 21, 33, 34 |
| C code | 6, 11, 15, 16, 18 |
| USB-C & power | 7, 8, 10, 23, 32 |
| Ports & LEDs | 17, 25 |
| RC filters | 22 |
| Op amps | 26 |
| AC signals | 27, 28, 35 |
| Morse | 30 |

## Q1 · Microcontroller

This code runs on your project. Which LED is lit?

```c
PORTA_DIR = 0b11111111;
PORTA_OUT = 0b11110111;
PORTC_DIR = 0b00100001;
PORTC_OUT = 0b11111110;
while (1) {}
```
Options: D1–D7

<details><summary>Answer</summary>

**D4**

PA3 is the only PORTA bit driven low (LEDs are active-low) and PC0 = 0 turns on the LED-enable transistor, so the LED on PA3 (D4) lights.

</details>

## Q2 · Circuits

The slope of a current-vs-voltage plot is 0.068 A/V. What is the resistance in ohms?

<details><summary>Answer</summary>

**14.71 Ω**

Slope = I/V = 1/R → R = 1/0.068 = 14.71 Ω.

</details>

## Q3 · Circuits

A lab power supply is programmed for 8.58 V and 0.443 A. What resistance draws the maximum power?

<details><summary>Answer</summary>

**19.37 Ω**

Both limits reached at once: R = 8.58/0.443 = 19.37 Ω.

</details>

## Q4 · Circuits

V1 = 4.2 V, R1 = 27.9 MΩ, R2 = 10.8 MΩ. Potential of X as measured by your 34461A DMM?

![Q4](https://raw.githubusercontent.com/cad281/ese123-fall2026/main/practice/images/q4.jpg)

<details><summary>Answer</summary>

**0.6590 V**

DMM (10 MΩ) loads R2: R2‖10 M = 5.192 MΩ. Vx = 4.2 × 5.192/(27.9 + 5.192) = 0.6590 V.

</details>

## Q5 · Circuits

V1 = 5.0 V, R1 = 400 Ω, R2 = 1500 Ω, R3 = 1700 Ω, R4 = 1300 Ω. Voltage at A?

![Q5](https://raw.githubusercontent.com/cad281/ese123-fall2026/main/practice/images/q5.jpg)

<details><summary>Answer</summary>

**2.763 V**

Trap: the top of R2 is wired to the right rail, which goes to ground, so R2, R3, R4 are all from A to ground. R2‖R3‖R4 = 494.0 Ω; VA = 5 × 494.0/(400 + 494.0) = 2.763 V.

</details>

## Q6 · C code

What is in b after this runs?

```c
int a = 6;
int b = 1;
for (int i = 1; i < a; i++) { b = b + i; }
```

<details><summary>Answer</summary>

**16**

b = 1 + (1+2+3+4+5) = 16.

</details>

## Q7 · USB-C & power

On disconnecting a chargeable USB device, your project: (select all)
- Disconnects power from the USB-C port
- Displays the battery capacity in mAh
- Displays the power delivered by the USB-C port
- Displays the total energy delivered during charging

<details><summary>Answer</summary>

**Disconnects power from the USB-C port; displays the total energy delivered**

The Lab 12 charger accumulates energy (J) and shows it when the device is removed, then turns the port off.

</details>

## Q8 · USB-C & power

Your project measures 0.227 V on CC1 and 5.00 V on CC2. What is connected?
(passive cable + device / active cable + device / active cable / passive cable / nothing)

<details><summary>Answer</summary>

**An active cable**

≈0.2 V on one CC line = Ra (active cable e-marker); 5 V on the other = open, no Rd → no device.

</details>

## Q9 · Microcontroller

What does this do?

```c
float v;
do {
    v = measure_AVDD();
    for (int i = 0; i < 200; i++) disp_float(v);
} while (v > 4.5);
```

<details><summary>Answer</summary>

**Displays the supply voltage while the voltage is above 4.5 V**

do-while: measure and display, repeat while v > 4.5.

</details>

## Q10 · USB-C & power

Lab 12 USB charger: each loop pass takes 0.666 s. AVDD = 5.065 V, USB current = 1.076 A. Energy delivered in one pass (J)?

<details><summary>Answer</summary>

**3.6297 J**

E = V·I·t = 5.065 × 1.076 × 0.666 = 3.6297 J.

</details>

## Q11 · C code

What is 0b00001011 ^ 0b01000111 as a decimal number?

<details><summary>Answer</summary>

**76**

XOR: 0b01001100 = 64 + 8 + 4 = 76.

</details>

## Q12 · Microcontroller

10-bit ADC, Vref = 4.3 V. Decimal result for an input of 3.263 V (single conversion)?

<details><summary>Answer</summary>

**776**

3.263/4.3 × 1023 = 776.3 → 776.

</details>

## Q13 · Microcontroller

What is in ADC0_MUXPOS after the Q9 snippet runs (decimal)?

<details><summary>Answer</summary>

**13**

measure_AVDD() sets ADC0_MUXPOS = 0b00001101 (AIN13).

</details>

## Q14 · Microcontroller

What does `while (ADC0_COMMAND) {}` do?

<details><summary>Answer</summary>

**Waits until an analog-to-digital conversion is complete**

ADC0_COMMAND stays 1 while converting and clears when done.

</details>

## Q15 · C code

`j = 0; for (i = 0; i < m; i++) { j = j + k; }` with k = 11, m = 3. Value of j?

<details><summary>Answer</summary>

**33**

Loop runs 3 times: 3 × 11 = 33.

</details>

## Q16 · C code

What value of i makes j equal 7?

```c
j = 4;
if ((i < 180) && (i > 65))
    if ((i % 61) == 0) {
        PORTE_OUT = 0b00001000;
        j = 7;
        for (int k = 0; k < 100; k++) disp_float(i);
    }
```

<details><summary>Answer</summary>

**122**

Need a multiple of 61 between 65 and 180: 122.

</details>

## Q17 · Ports & LEDs

Same code as Q16. Which LED can be illuminated? (D1–D9)

<details><summary>Answer</summary>

**D9**

PORTE_OUT bit 3 drives D9 on the project board.

</details>

## Q18 · C code

In C, j % k with j = 82, k = 13 (ints)?

<details><summary>Answer</summary>

**4**

82 = 6 × 13 + 4.

</details>

## Q19 · Circuits

V1 = 9.4 V, R1 = 364, R2 = 1353, R3 = 1513, R4 = 935, R5 = 1829, R6 = 1435 Ω. Vout?

![Q19](https://raw.githubusercontent.com/cad281/ese123-fall2026/main/practice/images/q19.jpg)

<details><summary>Answer</summary>

**4.445 V**

Vout is across R2‖R3 (716 Ω). R4‖R5‖R6 ≈ 432 Ω. Divider: Vout = 9.4 × 716/(364 + 716 + 432) ≈ 4.45 V.

</details>

## Q20 · Circuits

V1 = 5.8 V, V2 = 5.2 V, V3 = 8 V, R1 = 3734, R2 = 1785, R3 = 3062 Ω. Potential V across R1?

![Q20](https://raw.githubusercontent.com/cad281/ese123-fall2026/main/practice/images/q20.jpg)

<details><summary>Answer</summary>

**−1.305 V**

Single loop: find the net source voltage around the loop, I = Vnet/(R1+R2+R3), then V = ±I·R1 with the + and − marks shown.

</details>

## Q21 · Circuits

What is true for Ohm's law? (select all)
- applies to all electronic components
- uses the active sign convention
- uses the passive sign convention
- applies to resistors

<details><summary>Answer</summary>

**Passive sign convention; applies to resistors**

Not all parts are ohmic (LEDs, diodes).

</details>

## Q22 · RC filters

Where would you add a capacitor to make this a low-pass filter?

![Q22](https://raw.githubusercontent.com/cad281/ese123-fall2026/main/practice/images/q22.jpg)

<details><summary>Answer</summary>

**In parallel with R2**

The output across the capacitor is a low-pass: at high f the capacitor shorts Vout.

</details>

## Q23 · USB-C & power

When is USB charging permitted? (select all; CC1/CC2 voltages)
0.2/1.4, 0.2/5.0, 1.4/0.2, 1.4/5.0, 5.0/0.2, 5.0/1.4, 5.0/5.0

<details><summary>Answer</summary>

**0.2/1.4, 1.4/0.2, 1.4/5.0, 5.0/1.4**

Charging needs a device (Rd ≈ 1.4 V) on one CC line; the other may be open (5 V) or an active cable (0.2 V).

</details>

## Q24 · Microcontroller

Is the USB LED lit after this runs? (1 = lit, 0 = off)

```asm
ldi r18, 0b00011000
out VPORTC_DIR, r18
ldi r19, 0b01000001
out VPORTC_OUT, r19
```

<details><summary>Answer</summary>

**0**

Only PC3 and PC4 are outputs, and both are written 0. With the USB LED circuit on those pins it stays off.

</details>

## Q25 · Ports & LEDs

Which LED lights when you press DOWN?

```c
setup();
PORTC_DIR = 0b0011111;
PORTC_OUT = 0b1111110;
PORTA_DIR = 0b1111111;
while (1) {
    if ((PORTE_IN & 0b00000100) == 0) PORTA_OUT = 0b11111011;
    if ((PORTE_IN & 0b00000010) == 0) PORTA_OUT = 0b11111101;
    if ((PORTE_IN & 0b00000001) == 0) PORTA_OUT = 0b11111110;
}
```

<details><summary>Answer</summary>

**D5**

DOWN = PE2 (active-low). That sets PA2 = 0, which lights D5.

</details>

## Q26 · Op amps

A transimpedance amp has Z = 11.45 Ω and input current 657 mA. Output voltage?

<details><summary>Answer</summary>

**7.52 V**

V = Z·I = 11.45 × 0.657 = 7.52 V.

</details>

## Q27 · AC signals

120 Vrms, 60 Hz wall outlet. Lowest instantaneous voltage?

<details><summary>Answer</summary>

**−169.706 V**

Vpk = √2 × 120 = 169.7 V; the minimum is −169.7 V.

</details>

## Q28 · AC signals

120 Vrms, 60 Hz wall outlet. Angular frequency (rad/s)?

<details><summary>Answer</summary>

**376.991 rad/s**

ω = 2πf = 2π × 60 = 376.99 rad/s.

</details>

## Q29 · Microcontroller

Select all that are true for a crystal oscillator.
- high-accuracy frequency reference
- less accurate than the built-in oscillator but uses less power
- 32768 Hz because crystals are easier to make at that frequency
- 32768 Hz because it is easy to make circuits that generate 1 pulse/s

<details><summary>Answer</summary>

**High-accuracy reference; 32768 Hz because it is easy to divide to 1 Hz**

32768 = 2¹⁵: divide by 2 fifteen times to get 1 Hz.

</details>

## Q30 · Morse

This code blinks Morse (dit = 200 ms). What is the text?

```c
// on 3·dit, off 3·dit        → dash, letter gap
// on 1·dit, off 3·dit        → dot, letter gap
// on 1, off 1, on 1, off 1, on 1, off 3 → dot dot dot
// on 3·dit, off 7·dit        → dash, word gap
```

<details><summary>Answer</summary>

**TEST**

– = T, · = E, ··· = S, – = T.

</details>

## Q31 · Microcontroller

Assembly code: (select all)
- step-by-step listing of the actual instructions, in human-readable form
- best for large and complex applications
- best when exact control at the bit/instruction level is required
- portable between different microcontrollers

<details><summary>Answer</summary>

**Step-by-step instruction listing; best for exact bit/instruction-level control**

Assembly is not portable and not for big programs.

</details>

## Q32 · USB-C & power

A constant 2.048 W is delivered for 40 minutes. How many joules?

<details><summary>Answer</summary>

**4,915 J**

E = P·t = 2.048 × 2400 s = 4915 J.

</details>

## Q33 · Circuits

V1 = 11.5 V, R1 = 303, R2 = 182, R3 = 471, R4 = 294 Ω. Current A in mA?

![Q33](https://raw.githubusercontent.com/cad281/ese123-fall2026/main/practice/images/q33.jpg)

<details><summary>Answer</summary>

**17.414 mA**

Trace which nodes are actually the same wire first (redraw), then use Ohm's law on R4.

</details>

## Q34 · Circuits

A 47 Ω resistor is on the supply as shown. Set points 22.81 V, 0.529 A. Power in the resistor?

![Q34](https://raw.githubusercontent.com/cad281/ese123-fall2026/main/practice/images/q34.jpg)

<details><summary>Answer</summary>

**11.070 W**

22.81/47 = 0.485 A < 0.529 A, so the supply stays in voltage mode: P = V²/R = 22.81²/47 = 11.07 W.

</details>

## Q35 · AC signals

V1 = 3.44 Vrms, V2 = 5.76 Vrms in series. Equivalent potential?

![Q35](https://raw.githubusercontent.com/cad281/ese123-fall2026/main/practice/images/q35.jpg)

<details><summary>Answer</summary>

**Not enough information**

RMS values can't be added without knowing the phase between the two sources.

</details>
