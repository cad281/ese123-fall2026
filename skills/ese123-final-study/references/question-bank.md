# ESE 123 Final Exam Self-Test

46 questions from the ESE 123 final review slides and the 2023 practice final, sorted into six topics. Try each question first, then click **Answer** to check yourself.

Interactive version (with circuit and scope screenshots, progress tracking): open [`index.html`](index.html) in a browser.

## Contents
- [Circuit analysis](#circuit-analysis) (10)
- [Instruments & SPICE](#instruments--spice) (7)
- [C math & bit masks](#c-math--bit-masks) (10)
- [Ports, buttons & Morse](#ports-buttons--morse) (5)
- [Microcontroller](#microcontroller) (8)
- [USB-C & power](#usb-c--power) (6)

## Formula sheet

| Topic | Formula |
|---|---|
| Voltage divider | Vx = V·R2 / (R1+R2) |
| Parallel | 1/Rp = 1/Ra + 1/Rb + … |
| DMM loading | 34461A input ≈ 10 MΩ, in parallel with what you measure |
| I–V slope | slope = I/V = 1/R |
| Max power from a supply | R = Vset / Iset |
| Transimpedance | Z = Vout / Iin (Ω) |
| Sine | Vpk = √2·Vrms, ω = 2πf, f = 1/T |
| RMS of a stepped wave | √(Σ dutyᵢ·Vᵢ²) |
| 10-bit ADC (Vref 4.3 V) | code = Vin/Vref·1023, Vin = code/1023·Vref |
| Bit n mask | 1<<n (bit 4 = 16, bit 6 = 64) |
| C integer math | / truncates (21/2 = 10), % is the remainder |
| Buttons and LEDs | active-low: pressed = 0, LED on when pin = 0 |
| Morse timing | dot 1, dash 3, gap in letter 1, between letters 3, between words 7 |

## Circuit analysis

Dividers, parallel resistors, bridges, loops. Watch for the DMM loading trick and wires that send a resistor straight to ground.

### Final review Q9

The slope of a current versus voltage plot is 0.059 A/V. What is the corresponding resistance in ohms?

<details><summary>Answer</summary>

**16.95 Ω**

Slope of I vs V is I/V = 1/R, so R = 1/0.059 = 16.95 Ω.

</details>

### Final review Q10

A lab power supply is programmed for 9.28 volts and 0.412 amps. What resistance (in ohms) would draw the maximum power from this supply?

<details><summary>Answer</summary>

**22.52 Ω**

Maximum power is when both limits are hit at once: R = V/I = 9.28/0.412 = 22.52 Ω (P ≈ 3.82 W). Smaller R hits the current limit and the voltage drops; larger R draws less current.

</details>

### Final review Q12

For the circuit shown, V1 is 6.6 V, R1 is 29.6 kΩ, R2 is 15.8 kΩ. What is the potential of X relative to ground in volts?

![Final review Q12](images/p29.jpg)

<details><summary>Answer</summary>

**2.2969 V**

Voltage divider: Vx = V1·R2/(R1+R2) = 6.6 × 15.8 / 45.4 = 2.2969 V.

</details>

### Final review Q13

Same circuit: V1 is 2.6 V, R1 is 20.5 MΩ, R2 is 10.4 MΩ. What is the potential of X relative to ground in volts as measured by your 34461A DMM?

![Final review Q13](images/p31.jpg)

<details><summary>Answer</summary>

**0.5178 V**

Trick question: the DMM's 10 MΩ input is in parallel with R2. R2‖10 MΩ = 10.4·10/20.4 = 5.098 MΩ. Vx = 2.6 × 5.098/(20.5 + 5.098) = 0.5178 V. Without the meter it would be 0.857 V. Megaohm resistors = think loading.

</details>

### Final review Q16 (= practice Q19)

What is the voltage of point A in this circuit in volts? V1 is 5.0 V, R1 is 400 Ω, R2 is 1,500 Ω, R3 is 1,700 Ω, R4 is 1,300 Ω.

![Final review Q16 (= practice Q19)](images/p37.jpg)

<details><summary>Answer</summary>

**2.763 V**

Follow the wires: the top of R2 runs around the outside to ground, so R2, R3 and R4 all go from A to ground in parallel. Only R1 goes from V1 to A. Rp = 1/(1/1500 + 1/1700 + 1/1300) = 494.0 Ω. VA = 5 × 494.0/(400 + 494.0) = 2.763 V.

</details>

### Practice Q20

Same bridge. What is the current B (through R2) in amps? V1 is 7.0 V, R1 is 400 Ω, R2 is 1,200 Ω, R3 is 1,300 Ω, R4 is 1,400 Ω.

![Practice Q20](images/p88.jpg)

<details><summary>Answer</summary>

**0.003 A (3.03 mA)**

R2‖R3‖R4 = 1/(1/1200 + 1/1300 + 1/1400) = 431.6 Ω. VA = 7 × 431.6/(400 + 431.6) = 3.633 V. B is the current in R2: 3.633/1200 = 0.00303 A.

</details>

### Final review Q17

V1 is 4.3 V, V2 is 2.0 V, R1 is 141 Ω, and R2 is 173 Ω. What is the potential V (across R2, polarity as marked) in volts?

![Final review Q17](images/p39.jpg)

<details><summary>Answer</summary>

**−1.267 V**

One loop, the two sources oppose: I = (4.3 − 2.0)/(141 + 173) = 7.325 mA. Drop across R2 = 7.325 mA × 173 = 1.267 V. The current flows into R2 from the marked − side, so V = −1.267 V.

</details>

### Final review Q25

An amplifier has an input current of 0.225 A and an output voltage of 1.832 V. What is the transimpedance of this amplifier in ohms?

<details><summary>Answer</summary>

**8.142 Ω**

Transimpedance = Vout/Iin = 1.832/0.225 = 8.142 Ω.

</details>

### Practice Q7

Two resistors form a divider. One is 10 kΩ; the other must be larger than 10 kΩ. Input is 11.00 V and the desired output is 8.00 V. What is the other resistor in ohms?

<details><summary>Answer</summary>

**26,667 Ω**

Output is taken across the larger resistor R: 8 = 11·R/(R + 10k) → 8R + 80k = 11R → R = 80k/3 = 26,667 Ω.

</details>

### Practice Q19

Bridge circuit again: V1 5.0 V, R1 400 Ω, R2 1,500 Ω, R3 1,700 Ω, R4 1,300 Ω. Voltage of point A?

![Practice Q19](images/p86.jpg)

<details><summary>Answer</summary>

**2.763 V**

Identical to final review Q16. If you got it there, mark it here too.

</details>

## Instruments & SPICE

Reading the scope screen (V/div, s/div), DMM ohms modes, SPICE analysis types, wall-outlet sine facts.

### Final review Q8

Match the SPICE simulation type with what you would find on the horizontal axis: transient (.tran), ac (.ac), dc (.dc), operating point (.op). Choices: frequency, voltage (or current), time, none.

<details><summary>Answer</summary>

**.tran → time · .ac → frequency · .dc → voltage (or current) · .op → none**

.dc sweeps a source value, .op computes a single bias point, so there is no axis.

</details>

### Final review Q11

Select all that are true for the DMM's ohms function.

- [ ] 4-wire mode lets you measure resistance with any circuit, even ones that are powered on
- [ ] A built-in current source applies current through the test leads
- [ ] Hazardous voltages are present when the instrument indicates "Overload"
- [ ] You will get better accuracy using the four-wire mode with low resistances

<details><summary>Answer</summary>

**Built-in current source ✔ · Better accuracy with 4-wire for low R ✔**

The meter pushes a known current and reads the voltage. 4-wire removes lead resistance, which matters most for small R. Never measure ohms on a powered circuit; "Overload" just means out of range or open.

</details>

### Final review Q14

What is the rms voltage of the bottom trace in volts?

![Final review Q14](images/p33.jpg)

<details><summary>Answer</summary>

**9.014 V**

Channel 2 is 5 V/div. The trace sits at +10 V for 3/4 of the period and −5 V for 1/4. Vrms = √(0.75·10² + 0.25·(−5)²) = √81.25 = 9.014 V.

</details>

### Final review Q15

What is the angular frequency of the top trace in radians per second?

![Final review Q15](images/p35.jpg)

<details><summary>Answer</summary>

**62,831.853 rad/s**

50 µs/div × 10 divisions = 500 µs holds 5 cycles → T = 100 µs, f = 10 kHz. ω = 2πf = 62,831.853 rad/s.

</details>

### Practice Q3

Wall power in North America is a 120 Vrms sine wave at 60 Hz. What is the lowest instantaneous voltage you would measure from an outlet, in volts?

<details><summary>Answer</summary>

**−169.706 V**

Vpk = √2 × 120 = 169.7 V, and a sine swings to −Vpk. Common wrong answer: 0.

</details>

### Practice Q4

Same outlet. What is the angular frequency in rad/s?

<details><summary>Answer</summary>

**377 rad/s**

ω = 2π × 60 = 376.99 ≈ 377 rad/s.

</details>

### Practice Q10

What is true for the four-wire measurement technique?

- [ ] It provides better accuracy, especially when lead resistance is significant relative to the resistance you want to measure
- [ ] It reduces the potential for fire
- [ ] It will fail if the resistance is large
- [ ] It is used when the device under test is powered up

<details><summary>Answer</summary>

**Better accuracy when lead resistance is significant**

Two wires carry the current, two separate wires sense the voltage right at the part, so lead resistance drops out.

</details>

## C math & bit masks

Integer division, modulo, AND/XOR, hex and binary literals, counting loop iterations.

### Final review Q2

Bits are numbered 7 (MSB) to 0 (LSB). You want if (PORTD_IN & x) to detect if bit 6 is set and ignore everything else. What decimal value is x?

<details><summary>Answer</summary>

**64**

x = 1<<6 = 0b01000000 = 64.

</details>

### Practice Q11

Same idea: if (PORTA_IN & x) should detect bit 4. Decimal x?

<details><summary>Answer</summary>

**16**

1<<4 = 0b00010000 = 16.

</details>

### Final review Q3

What is the decimal integer 55 % 0b00001010 in C?

<details><summary>Answer</summary>

**5**

0b00001010 = 10. 55 % 10 = 5.

</details>

### Final review Q6

What is the decimal integer 21 / 0x2 in C?

<details><summary>Answer</summary>

**10**

0x2 = 2. Integer division truncates: 21/2 = 10.

</details>

### Practice Q13

What is the integer 170 % 23 in C?

<details><summary>Answer</summary>

**9**

23 × 7 = 161, 170 − 161 = 9.

</details>

### Practice Q14

What is the integer 100 / 23 in C?

<details><summary>Answer</summary>

**4**

23 × 4 = 92 ≤ 100 < 115. Integer division drops the remainder.

</details>

### Final review Q19

What is 0x71 bitwise ANDed with 0xF? Answer in decimal.

<details><summary>Answer</summary>

**1**

0111 0001 & 0000 1111 = 0000 0001 = 1. AND with 0xF keeps only the low nibble.

</details>

### Practice Q1

What is 134 (decimal) XOR 0b00000011? Answer in decimal.

<details><summary>Answer</summary>

**133**

134 = 1000 0110. XOR 0000 0011 flips the two low bits → 1000 0101 = 133.

</details>

### Final review Q18

What value is in b after this code runs?

```c
int a = 5;
int b = 9;
for (int i = 1; i < a; i++)
{
    b = b + i;
}
```

<details><summary>Answer</summary>

**19**

i runs 1, 2, 3, 4 (stops before 5). b = 9 + 1 + 2 + 3 + 4 = 19.

</details>

### Practice Q2

What value is in s after this runs? x is an int equal to 5.

```c
int s = 0;
for (int i=1; i<x; i++)
{
    s += 1;
}
```

<details><summary>Answer</summary>

**4**

i = 1, 2, 3, 4 → four iterations.

</details>

## Ports, buttons & Morse

Everything here is active-low: a pressed button reads 0 and an LED lights when its pin is driven 0.

### Final review Q4

This code is used with your circuit: if (PORTE_IN & 0b00000001). What will cause the IF to execute its statement?

- [ ] UP pressed
- [ ] UP NOT pressed
- [ ] OK pressed
- [ ] OK NOT pressed
- [ ] DOWN pressed
- [ ] DOWN NOT pressed

<details><summary>Answer</summary>

**The UP button is NOT pressed**

Bit 0 of PORTE is UP (bit 1 is OK). Buttons are active-low: pressed pulls the pin to 0, released reads 1. The AND is true when bit 0 is 1 → not pressed.

</details>

### Practice Q15

if (PORTE_IN & 0b00000010). This IF executes when which is true?

- [ ] UP pressed
- [ ] UP NOT pressed
- [ ] OK pressed
- [ ] OK NOT pressed
- [ ] DOWN pressed
- [ ] DOWN NOT pressed

<details><summary>Answer</summary>

**The OK button is NOT pressed**

Bit 1 = OK. Active-low again, so a 1 means released.

</details>

### Final review Q7

This code is running on your project. Which LED (D1–D7) is illuminated?

```c
PORTA_DIR = 0b11111111;
PORTA_OUT = 0b11011111;
PORTC_DIR = 0b00100001;
PORTC_OUT = 0b11111110;
while (1) {}
```

<details><summary>Answer</summary>

**D2**

Only one PORTA pin is driven low: PA5 (bit 5 is the 0). LEDs light when their pin is low, the same rule as the Morse questions. On the lab board, PA5 drives D2; confirm with your schematic.

</details>

### Final review Q5

This code displays text in Morse code, as in your lab. What is the text? (setup: PORTA all outputs, PORTC_DIR = 0b00100001, PORTC_OUT = 0b11111110)

```c
// LED on = PORTA_OUT 0x00, off = 0xFF
on 200, off 600
on 200, off 200, on 600, off 600
on 200, off 200, on 200, off 200, on 200, off 600
on 600, off 200, on 200, off 200, on 600, off 200, on 600, off 1400
```

<details><summary>Answer</summary>

**EASY**

LED is on when PORTA_OUT = 0. On 200 = dot, on 600 = dash; off 600 ends a letter, off 1400 ends the word. · | ·− | ··· | −·−− = E A S Y.

</details>

### Practice Q16

Same idea with #define dit 200 and PORTC_OUT bit 0 (0 = LED on). What is the text?

```c
on 3*dit, off 3*dit
on dit,   off 3*dit
on dit, off dit, on dit, off dit, on dit, off 3*dit
on 3*dit, off 7*dit
```

<details><summary>Answer</summary>

**TEST**

− | · | ··· | − = T E S T. Dash = 3 dits on, letter gap = 3 dits off, word gap = 7 dits off.

</details>

## Microcontroller

ADC conversion and MUXPOS, the RTC and its crystal, what assembly is, what lives in flash.

### Final review Q20

The 10-bit ADC returns 0 for 0 V and 0b1111111111 for the 4.3 V reference. What decimal result for a 2.446 V input?

<details><summary>Answer</summary>

**582**

code = 2.446/4.3 × 1023 = 581.9 → 582.

</details>

### Practice Q8

Same ADC. The raw result is 500 (decimal). What is the input voltage in volts?

<details><summary>Answer</summary>

**2.102 V**

V = 500/1023 × 4.3 = 2.102 V. Common wrong answer: 4.199 (that is not the scaling).

</details>

### Final review Q21 (= practice Q9)

What is ADC0_MUXPOS used for? (select all that are true)

- [ ] It starts the ADC conversion
- [ ] It selects the reference voltage for the ADC
- [ ] It selects the input voltage source for the ADC
- [ ] It indicates whether the ADC is busy or not
- [ ] It selects the output voltage of the ADC

<details><summary>Answer</summary>

**It selects the input voltage source for the ADC**

MUX = multiplexer, POS = positive input: it picks which pin or channel the ADC measures.

</details>

### Practice Q9

What is the function of ADC0_MUXPOS? (single choice)

<details><summary>Answer</summary>

**It selects the input voltage source for the ADC**

Same fact as final review Q21.

</details>

### Final review Q26

Alien RTC code. How many minutes are there in an alien hour?

```c
if (RTC_INTFLAGS & 0b00000001)
{
    RTC_INTFLAGS = 0b00000001;
    min++;
    if (min == 32)
    {
        min = 0;
        hr++;
        if (hr == 25) { hr = 0; }
    }
}
```

<details><summary>Answer</summary>

**32**

min resets at 32, so minutes run 0–31: 32 per hour. Hours run 0–24: 25 per day. Writing 1 to INTFLAGS clears the flag.

</details>

### Practice Q12

Select all that are true for a crystal oscillator.

- [ ] It provides a high accuracy frequency reference
- [ ] It uses less power than the built-in oscillator
- [ ] It oscillates at 32768 Hz because it is easier to make crystals that oscillate at this frequency
- [ ] It oscillates at 32768 Hz because it is easier to make circuits that generate one pulse per second

<details><summary>Answer</summary>

**High-accuracy frequency reference ✔ · 32768 Hz makes one pulse per second easy ✔**

32768 = 2¹⁵, so a 15-bit counter overflows exactly once per second.

</details>

### Practice Q17

Assembly code: (select all that apply)

- [ ] is a step by step listing of the actual instructions the microcontroller performs, in human readable form
- [ ] is best for large and complex applications
- [ ] is best when exact control at the bit and instruction level is required
- [ ] is portable between devices, even ones that use different types of microcontrollers

<details><summary>Answer</summary>

**Step-by-step human-readable listing ✔ · Exact bit/instruction control ✔**

Assembly is tied to one processor family, so it is not portable and not suited to big applications.

</details>

### Practice Q18

What is stored on the flash memory of your microcontroller?

- [ ] the C source code
- [ ] the assembly language version of the C source code
- [ ] the machine language instructions
- [ ] the linker files

<details><summary>Answer</summary>

**The machine language instructions**

The compiler and linker turn C into a binary image of machine code; only that gets programmed into flash.

</details>

## USB-C & power

CC-line detection, why USB-C charging is risky, your project's behaviour, super capacitors.

### Final review Q1 (≈ practice Q6)

USB-C charging poses challenges not present in earlier USB standards. Select all that apply.

- [ ] USB-C cables may contain chips
- [ ] USB-C cables must contain chips
- [ ] USB-C cables can be inserted either way around, potentially reversing the polarity
- [ ] USB-C can provide currents that are dangerous for some cables
- [ ] USB-C does not identify charging roles with different connectors
- [ ] USB-C can provide voltages that are dangerous for some devices

<details><summary>Answer</summary>

**May contain chips ✔ · Dangerous currents for cables ✔ · Roles not set by connector ✔ · Dangerous voltages for devices ✔**

Not "must contain chips" (only e-marked 5 A or active cables do). Flipping the plug does not reverse polarity; the pinout is symmetric.

</details>

### Practice Q6

Same question, four options: dangerous voltages for devices · dangerous currents for cables · does not identify charging roles with different connectors · reversible insertion may reverse polarity.

<details><summary>Answer</summary>

**First three ✔ · polarity reversal ✘**

The student in the sample lost points for missing "does not identify charging roles with different connectors". Both ends are the same plug, so source and sink are found through the CC lines.

</details>

### Practice Q5

Which applies to the detection of a USB-C device for charging?

- [ ] Both CC lines must be pulled down
- [ ] One of the CC lines will be pulled down to indicate a device is connected
- [ ] Connection is detected only after the device draws power
- [ ] Device connection is not detected

<details><summary>Answer</summary>

**One of the CC lines is pulled down**

The cable carries only one CC wire through; which one is pulled down also tells the plug orientation.

</details>

### Final review Q22

CC1 measures 1.032 V and CC2 measures 4.96 V. What is connected to your project?

- [ ] Another USB power supply
- [ ] Nothing
- [ ] A chargeable USB device with a passive cable
- [ ] A chargeable USB device with an active cable

<details><summary>Answer</summary>

**A chargeable USB device with a passive cable**

CC1 ≈ 1 V means the sink's Rd pull-down is present: a device is attached. CC2 stays at the full pull-up, so there is no Ra load from an active (e-marked) cable: the cable is passive.

</details>

### Final review Q23

Upon disconnection of a chargeable USB device, your project: (select all that are true)

- [ ] Displays the battery capacity in mAh
- [ ] Disconnects power from the USB-C port
- [ ] Displays the total energy consumed during the charging operation
- [ ] Displays the power delivered by the USB-C port

<details><summary>Answer</summary>

**Disconnects power ✔ · Displays total energy consumed ✔**

Power delivered is shown while charging, not after. The project never knows the battery's mAh rating.

</details>

### Final review Q24

A super capacitor: (select all that are true)

- [ ] Prevents back filling of the power supply
- [ ] Is polar
- [ ] Has a lot of capacitance
- [ ] Stores energy to keep the clock running for a brief power interruption

<details><summary>Answer</summary>

**Is polar ✔ · Lots of capacitance ✔ · Keeps the clock running ✔**

Blocking back-flow is a diode's job, not the capacitor's.

</details>

---
Sources: ESE 123 final review slides and the 2023 practice final. Worked explanations were added for study. For the LED question (D2), check the pin-to-LED mapping against the board schematic.
