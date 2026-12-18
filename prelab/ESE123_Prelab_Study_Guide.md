# ESE 123 Pre-lab Study Guide: Pre-labs 1–12

A plain-English guide to every ESE 123 pre-lab: what each one is about, the formulas you need, and a simple worked example. Pre-labs 2 and 3 are Brightspace quizzes with no PDF, so their sections are drawn from the Lab 2 and Lab 3 handouts in [handouts/](../handouts/).

**Contents:** [Core pattern](#the-core-pattern-a-two-element-voltage-divider) · [1](#pre-lab-1-resistor-power-and-derating) · [2](#pre-lab-2-digital-multimeter-kvl-series-and-parallel) · [3](#pre-lab-3-spice-basics-voltage-divider-and-soldering) · [4](#pre-lab-4-transient-simulation-and-rms-voltage) · [5](#pre-lab-5-capacitors-time-constant-and-ac-simulation) · [6](#pre-lab-6-rc-filters-and-op-amps) · [7](#pre-lab-7-avr-assembly-bit-operations-and-loop-timing) · [8](#pre-lab-8-morse-code-sos-and-turning-on-the-leds) · [9](#pre-lab-9-integer-math-and-button-masking) · [10](#pre-lab-10-crystal-oscillator-and-real-time-counter-rtc) · [11](#pre-lab-11-adc-multiplexer-and-multiple-measurements) · [12](#pre-lab-12-usb-c-cc-detection) · [Inductors](#inductors-and-lc-filters) · [Cheat sheet](#formula-cheat-sheet)

---

## The Core Pattern: A Two-Element Voltage Divider

Most circuits in these pre-labs share one structure: one element on top, one on the bottom, and we read the voltage at the middle node. One rule explains them all: **no current means no voltage drop (V = I·R; if I = 0, then V = 0).**

- Nothing pulling down: the middle node equals the top voltage (e.g., 5 V).
- Something pulling down: the middle node is a proportional divider.
- Bottom tied straight to ground: the middle node is about 0 V.

```
V_mid = V_top × R_bottom / (R_top + R_bottom)
```

| Circuit | Top | Bottom | What the middle node reads |
| --- | --- | --- | --- |
| USB-C CC line | 22 kΩ pull-up (charger) | 5.1 kΩ (device) or 1 kΩ (cable chip) | Nothing: 5 V; device: ≈0.94 V; cable only: ≈0.2 V |
| Push button | Pull-up resistor | Button to ground | Released = 1, pressed = 0 |
| AVDD measurement | R6 | R7 | Scales 5 V down into the ADC's 4.3 V range |
| RC low-pass | R | C | Low frequency: output ≈ input; high frequency: ≈ 0 |
| RC high-pass | C | R | Blocks DC, passes high frequencies |
| LR low-pass | L | R | Passes low frequencies, blocks high |
| Non-inverting op-amp | R1 (feedback) | R2 (to ground) | Sets gain = 1 + R1/R2 |

**Example:** A USB-C charger connected to a phone reads CC = 5 × 5.1 / (22 + 5.1) ≈ 0.94 V.

A resistor's "strength" is fixed. A capacitor's and an inductor's strength change with frequency, which is why the same structure can also act as a filter.

---

## Pre-lab 1: Resistor Power and Derating

Before measuring a resistor's I-V curve, find the largest voltage and current it can take without overheating. Resistors turn electrical energy into heat. We **derate** them, running them at less than their rating, for reliability and to avoid burns: the lab's ¼ W resistors are derated by a factor of 2, so we use **at most ⅛ W**.

- Power is voltage times current, and Ohm's law (V = I·R) gives two more forms.
- Solve for the current or voltage that reaches the power limit. The lab supplies can't go negative, so only the positive root matters.
- Derated power = rated power ÷ derating factor.

```
P = I·V = I²·R = V²/R
I_max = √(P_max / R)
V_max = √(P_max · R)
```

**Example (handout):** A 20 Ω, 5 W resistor derated by 2 → P_max = 2.5 W → V_max = √(2.5 × 20) = √50 ≈ 7.07 V.

**Example (lab resistor):** A 1 kΩ, ¼ W resistor derated to ⅛ W → I_max = √(0.125 / 1000) ≈ 11.2 mA and V_max = √(0.125 × 1000) ≈ 11.2 V.

---

## Pre-lab 2: Digital Multimeter, KVL, Series and Parallel

Pre-lab 2 is a Brightspace quiz (no PDF); this section is drawn from the Lab 2 handout. The key safety idea: **the voltmeter and ammeter inputs are different, so don't use the wrong one.**

- **Voltmeter:** very high input resistance (about 10 MΩ). Connect it **across** (in parallel with) the part. It draws almost no current, so probing is safe.
- **Ammeter:** very low input resistance (under 1 Ω, like a wire). **Break the circuit** and put it **in series**. Never put it across a voltage source.
- **Ohmmeter:** forces a known current I through R and measures V, then computes R = V / I. Wire resistance adds error (R + 2·R_wire). The **4-wire** method fixes this for small resistances.
- **KVL:** the voltages around any closed loop add to zero. Sources in series add.

```
P_meter = V² / R_in
R_series   = R1 + R2
R_parallel = R1·R2 / (R1 + R2)
```

**Example (why the inputs matter):** At 25 V, the voltage input (R_in = 10⁷ Ω) absorbs 25² / 10⁷ ≈ 63 µW. The current input (R_in ≈ 1 Ω) placed across the same 25 V would absorb 625 W.

**Example (series sources):** A 1 V and a 2 V supply in series (aiding) across a 300 Ω resistor → V = 3 V, I = 3 / 300 = 10 mA.

---

## Pre-lab 3: SPICE Basics (Voltage Divider) and Soldering

Pre-lab 3 is a Brightspace quiz (no PDF); this section is drawn from the Lab 3 handout. LTspice solves every node voltage relative to a reference node, **node 0 (GND)**, which you must place.

- **Netlist:** the text form of a circuit. A line like `R1 N001 Vout 1k` means R1 connects nodes N001 and Vout and is 1 kΩ.
- **Directives start with a period:** `.OP` solves the dc operating point (all node voltages and device currents).
- **Prefixes:** k = kilo, m = milli, and **MEG** = mega (m is milli, not mega).
- **Soldering:** resistors go on the component side; the J2 programming header goes on the solder side using the fixture. Solder its center pin first, then the other two.

```
V_out = V_in × R2 / (R1 + R2)
```

**Example (handout circuit):** 3 V across 1 kΩ (top) and 2 kΩ (bottom) → V_out = 3 × 2k / (1k + 2k) = 2 V, and I = 3 V / 3 kΩ = 1 mA. The `.OP` result should show exactly this.

---

## Pre-lab 4: Transient Simulation and RMS Voltage

`.tran` simulates voltage (or current, or power) **versus time**. `.tran 3ms` shows three full cycles of a 1 kHz sine wave.

- **Power in SPICE:** plot `V(n001) * I(R1)`. For a sine wave across a resistor, the power wave has **twice the frequency** and **never goes negative**, because a resistor only absorbs power.
- **RMS** is the "heating-equivalent" dc value: the square root of the average of V².
- **Duty cycle** D = t_H / T is the fraction of the period the wave is high.

```
V_rms = √⟨V(t)²⟩
Rectangular wave:        V_rms = √(V_H²·D + V_L²·(1 − D))
Rectangular, V_L = 0:    V_rms = V_H·√D
Sine wave (no offset):   V_rms = V_p / √2,   V_pp = 2·V_p
```

**Example (square wave):** A 0 V to 5 V wave with D = 25% → V_rms = 5 × √0.25 = 2.5 V.

**Example (sine):** The handout's sine has 0.5 V amplitude → V_pp = 1 V and V_rms = 0.5 / √2 ≈ 0.354 V.

---

## Pre-lab 5: Capacitors, Time Constant, and AC Simulation

A capacitor stores energy in an electric field and **takes time to charge**. A series resistor slows charging, and so does a bigger capacitor. The **time constant** τ = RC compares that delay with the signal's period T.

- **Slow signal (T ≫ τ):** the capacitor keeps up. Little current flows, R drops almost nothing, so the voltage across C ≈ the source.
- **Fast signal (T ≪ τ):** the capacitor never charges before the sine reverses. V across C ≈ 0 and V across R ≈ the source.
- Output across C → **low-pass**. Swap R and C (output across R) → **high-pass**.
- **`.ac dec 10 1 100meg`** sweeps frequency on a log axis: `dec` = points per decade, 10 points, from 1 Hz to the end frequency. (Note: in SPICE `100meg` is 100 MHz, while the handout's text says 10 MHz.)
- Where the voltages across R and C cross is near the **half-power point**, used to characterize the filter.

```
τ = R·C
I = Δq / Δt
f_c = 1 / (2π·R·C)      (half-power point)
```

**Example (handout):** R = 1 kΩ, C = 1 µF → τ = 1 ms. With T = 100 ms (T ≫ τ), V_C ≈ V_source. With T = 1 µs (T ≪ τ), V_C ≈ 0. The crossing point is near f_c = 1 / (2π × 0.001) ≈ 159 Hz.

---

## Pre-lab 6: RC Filters and Op-Amps

With the same R and C, taking the output across C gives a **low-pass** filter; taking it across R gives a **high-pass** filter. A capacitor acts like an open circuit at low frequency and like a wire at high frequency.

- **Low-pass (R on top, C on bottom):** At DC, C is open, so no current flows and R has no voltage drop. Output = input. At high frequency, C shorts the output to ground: output ≈ 0. Used for smoothing and noise removal.
- **High-pass (C on top, R on bottom):** The opposite: blocks DC, passes changes.
- **Inverting amplifier:** gain = −Rf / Rin (output is inverted).
- **Non-inverting amplifier:** gain = 1 + R1 / R2. The + input draws almost no current, so placing it after an RC filter doesn't disturb the filter, and it can add gain. With R1 = wire and R2 removed, gain = 1: a **voltage follower (buffer)**.

```
Xc  = 1 / (2πfC)
fc  = 1 / (2πRC)
Av (inverting)     = −Rf / Rin
Av (non-inverting) = 1 + R1 / R2
```

**Example:** R = 1 kΩ, C = 1 µF → fc = 1 / (2π × 0.001) ≈ 159 Hz. Signals well below 159 Hz pass; well above are blocked. Pre-lab 11's note that "AVDD is the same DC voltage as VDD but with less noise" is a low-pass filter at work. Add a non-inverting amp with R1 = 9 kΩ, R2 = 1 kΩ (gain 10), and a 0.3 V input becomes 3 V.

---

## Pre-lab 7: AVR Assembly, Bit Operations, and Loop Timing

To change one bit, always **read → modify with a mask → write back**, so the other bits on the port stay unchanged.

- **ORI sets bits:** anything OR 1 = 1; OR 0 leaves it alone. The mask has a 1 only at the target bit, e.g., 0b00010000.
- **ANDI clears bits:** anything AND 0 = 0; AND 1 leaves it alone. The mask is inverted: a 0 only at the target bit, e.g., 0b11101111.
- **LDI, ORI, ANDI only work on r16–r31.** Keep the loop counter and the port value in different registers.
- **Cycle counts:** LDI, NOP, DEC = 1 cycle each; BRNE = 2 cycles when it branches, 1 when it doesn't; a label takes 0 cycles.

```
cycles = 1 + 2n + 2(n − 1) + 1      (LDI n; loop: NOP; DEC; BRNE)
```

**Report answers:**

Set bit 4 of PORTD_OUT high:

```asm
LDS  r24, PORTD_OUT
ORI  r24, 0b00010000    ; bit 4 = 1
STS  PORTD_OUT, r24
```

Set high, delay 3 cycles, set low, delay 1 cycle, repeated 8 times:

```asm
        LDI  r25, 8             ; loop counter
repeat:
        LDS  r24, PORTD_OUT
        ORI  r24, 0b00010000    ; bit 4 = 1
        STS  PORTD_OUT, r24
        NOP
        NOP
        NOP
        ANDI r24, 0b11101111    ; bit 4 = 0
        STS  PORTD_OUT, r24
        NOP
        DEC  r25
        BRNE repeat
```

(Alternatives on this chip: write the mask to `PORTD_OUTSET` / `PORTD_OUTCLR`, or use `SBI` / `CBI` on `VPORTD_OUT, 4`. Use whichever form the course taught.)

**Example:** The handout's loop with n = 10 takes 40 cycles ≈ 2 µs, so the instruction clock is 20 MHz (50 ns per cycle). Watch out: `LDI r24, 0` makes DEC wrap 0 → 255, so the loop runs 256 times.

---

## Pre-lab 8: Morse Code (SOS) and Turning On the LEDs

Morse code is a **binary serial code**: the light is on or off, and the information is in the **timing**. The basic time unit is the **dit**.

- **Dot:** 1 dit on, then 1 dit off. **Dash:** 3 dits on, then 1 dit off.
- **Between letters:** 3 dits dark in total. Each dot or dash already ends with 1 dit off, so **add 2 more**. Without it, "I" (••) + "S" (•••) would look like "5" (•••••).
- **Between words:** 7 dits dark in total: the 1 dit built in, + 2, + **4 more**.
- **End of sentence:** send the word "STOP".
- **Hardware:** LEDs D2–D7 are on PORTA through resistor pack RP2 and light with a **0** (active-low). They only get power when PNP transistor **Q5** is on, and Q5 is driven by **PC0**. A PNP turns on with a **0**, and the pin must first be made an output (direction bit = 1).

```
Dot  = 1 on + 1 off = 2 dits
Dash = 3 on + 1 off = 4 dits
Letter gap: +2 dits     Word gap: +4 more dits (7 dark in total)
```

```c
PORTC_DIR = 0b00000001;   // PC0 (bit 0) is an output
PORTC_OUT = 0b11111110;   // PC0 = 0 → Q5 (PNP) on → D2–D7 powered
```

**Example (handout Q1):** "9" is − − − − • (four dashes, one dot). Symbol: 4 × 4 + 1 × 2 = 18 dits, plus 2 for the letter gap = **20 dits**. At 200 ms per dit: 20 × 0.2 = **4.0 s**.

**LED table:** D2 → PORTA bit 5 → pin 38 is given. On our board the others follow down the same port: D3 → PA4, D4 → PA3, D5 → PA2, D6 → PA1, D7 → PA0 (pins 37 down to 33). This is a graded question, so trace each LED through RP2 on the schematic to confirm.

---

## Pre-lab 9: Integer Math and Button Masking

Integer division `/` keeps only the quotient; `%` gives the remainder: 75 / 54 = 1, 75 % 54 = 21. Check odd/even with the remainder: `X % 2 == 0` means even.

```c
if (X % 2 == 0)
{
    X = X + 2;   // even
}
else
{
    X = X - 1;   // odd
}
```

Tip: `char` is signed, so a negative odd X gives `X % 2 == -1`. Writing `X % 2 != 0` for "odd" is safer.

Buttons are **active-low**: the pin has a pull-up, so it reads 1 when released and 0 when pressed (shorted to ground). This is the same idea as the CC pull-up. A mask keeps one bit and clears the rest.

```c
#define DOWN_MASK (1 << n)   // n = DOWN button's pin (see schematic)

return (PORTx_IN & DOWN_MASK);          // Q5: returns 0 when pressed

if ((PORTx_IN & DOWN_MASK) == 0)        // Q6: clear ticks when pressed
{
    ticks = 0;
}
```

- When released, `PORTx_IN & DOWN_MASK` returns the bit in its own position (e.g., 0b00001000 = 8), not 1. That is why the question says "anything else."
- **Always use parentheses:** `==` has higher precedence than `&`. `PORTx_IN & 0x08 == 0` evaluates `0x08 == 0` first (= 0), so the condition is always false.

**Example:** PORTx_IN = 0b11110111, DOWN_MASK = 0b00001000. The AND result is 0, so DOWN is pressed.

**To do:** Fill in the actual PORTx and pin n for DOWN from the schematic at the end of the handout.

---

## Pre-lab 10: Crystal Oscillator and Real-Time Counter (RTC)

A quartz crystal is like a tuning fork: it vibrates at a very stable frequency. The built-in oscillator is only accurate to ±4%, which would gain or lose about 58 minutes per day (1440 min × 4%).

- **32768 = 2^15.** Each divide-by-2 stage halves the frequency; 15 stages give exactly 1 Hz. This divider chain is the **prescaler**.
- **The RTC** is a 16-bit counter. CNT increments on every clock.
- When CNT equals PER, the next clock resets CNT to 0 and raises the **Overflow** flag (LSB of `RTC_INTFLAGS`). The program just checks this flag.
- CNT counts from 0, so to overflow every N seconds, set **PER = N − 1**.

```
T_tick     = prescaler / 32768   (seconds)
t          = CNT × T_tick
T_overflow = (PER + 1) × T_tick
```

| Use | Prescaler | One tick | Max 16-bit count time |
| --- | --- | --- | --- |
| Stopwatch | 1 | ≈30.5 µs | 2 s |
| Clock | 32768 | 1 s | ≈18.2 hours |

**Example:** Prescaler = 32768, PER = 59. CNT counts 0 through 59 (60 states), so Overflow fires every 60 seconds: one minute.

---

## Pre-lab 11: ADC, Multiplexer, and Multiple Measurements

A 10-bit ADC is like a ruler with 1024 marks (0 to 1023). The reference voltage Vref is the ruler's length. Any input above Vref reads 1023.

- **Voltage divider (R6/R7):** AVDD is about 5 V, which exceeds the 4.3 V range, so it is scaled down first and multiplied back afterward.
- **Current measurement:** The ADC only measures voltage, so a transimpedance amplifier converts current to voltage (V = I × transimpedance). Divide back to get the current.
- **Multiplexer:** One ADC measures four things. Write the channel number to `ADC0_MUXPOS`: AIN12 = current, AIN13 = AVDD, AIN14 = CC1, AIN15 = CC2.
- **Starting a conversion:** Write 1 to the LSB of `ADC0_COMMAND`. Hardware clears it when done; the code waits with `while (ADC0_COMMAND)`.
- **Multiple measurements:** `ADC0_RES` is the **sum** of N readings, not the average. N can only be 1, 2, 4, … 64, because dividing by a power of 2 is just a right shift.

```
ADC0_RES = N × (Vin / Vref) × 1023
Vin      = ADC0_RES × Vref / (N × 1023)
```

**Example:** N = 64, Vref = 5 V, input 1 V → ADC0_RES = 64 × (1/5) × 1023 ≈ 13094. The line `cc1 = 5.0 * RES / (1023.0 * 64.0)` in `measure_cc1` is exactly this formula with Vref = 5 V and N = 64.

---

## Pre-lab 12: USB-C CC Detection

The charger only has a resistor and a voltmeter (the ADC), so it can only tell what is plugged in from the CC voltage. It turns on power **only when a CC line reads between 0.7 V and 1.31 V.**

- **22 kΩ pull-ups (R9, R10)** sit on the charger (our board), one on each CC line. Their value also tells the device "I can supply 1.5 A."
- **5.1 kΩ pull-down** sits inside the device: "I am a device and I want power."
- **1 kΩ pull-down** sits inside an e-marked cable: "I am a cable with a chip; please power me (VCONN)."
- **CC1 and CC2 are physically identical.** The plug is reversible, so which one carries through the cable depends on orientation. That is why both must be measured.

| CC reading (one / other) | Meaning | Power on? |
| --- | --- | --- |
| 5 V / 5 V | Nothing connected | No |
| ≈0.94 V / 5 V | Device + plain cable | Yes |
| ≈0.94 V / 0.2 V | Device + e-marked cable | Yes |
| 0.2 V / 5 V | E-marked cable only, no device | No |

**Example:** Plug two chargers into each other. Both sides only have pull-ups, so CC stays high and never enters the window. Neither side turns on power. This is how the "5 V charger connected to a 48 V charger" disaster from the handout is prevented.

**Note:** With the handout's resistor values, the theoretical reading is ≈0.94 V. A reading of 1.4 V would be above the 1.31 V limit; verify it on the bench.

The CC measurement uses VDD (5 V) as the ADC reference because CC is 5 V when nothing is connected, and the band-gap reference can only measure up to 4.3 V.

---

## Inductors and LC Filters

An inductor is a coil that resists sudden changes in **current**, like a heavy flywheel. It is the mirror image of a capacitor: a wire at DC, an open circuit at high frequency.

```
V_L = L · di/dt
X_L = 2πfL
```

| | Resistor R | Capacitor C | Inductor L |
| --- | --- | --- | --- |
| DC / low frequency | Fixed value | Open | Wire |
| High frequency | Fixed value | Wire | Open |
| Resists sudden change in | — | Voltage (bucket) | Current (flywheel) |
| Energy goes to | Heat | Electric field | Magnetic field |

- **Ferrite bead:** The lump on a power cable. Passes DC, blocks high-frequency noise.
- **Buck converter:** A USB charger stepping 20 V down to 5 V stores and releases energy in an inductor, so almost nothing is wasted as heat. A resistor divider would burn the extra voltage as heat.
- **Motors and relays:** These are coils. Switching off suddenly makes di/dt huge, producing a high voltage spike that can destroy the transistor. A **flyback diode** across the coil gives the current a safe path to decay.
- **LR low-pass:** L in series, output across R. Low frequencies pass; high frequencies are blocked.
- **LC filter:** L in series, C to ground. L blocks high frequencies and C shunts whatever leaks through to ground, giving cleaner filtering than either alone.

**Example:** At a buck converter's output, the switching leaves high-frequency ripple. An LC filter evens out the current (L) and smooths the voltage (C), giving a steady 5 V.

---

## Formula Cheat Sheet

| Topic | Formula | Remember |
| --- | --- | --- |
| Resistor power (PL 1) | P = I·V = I²R = V²/R | Derate ¼ W → ⅛ W |
| Max current / voltage (PL 1) | I_max = √(P_max/R), V_max = √(P_max·R) | 20 Ω, 2.5 W → 7.07 V |
| Series / parallel (PL 2) | R1 + R2 ; R1·R2/(R1 + R2) | Ammeter in series, voltmeter across |
| Meter power (PL 2) | P = V²/R_in | Wrong input can absorb 625 W |
| RMS, rectangular (PL 4) | √(V_H²·D + V_L²·(1 − D)) | V_L = 0 → V_H·√D |
| RMS, sine (PL 4) | V_p/√2, V_pp = 2·V_p | 0.5 V peak → 0.354 V |
| Time constant (PL 5) | τ = R·C | 1 kΩ, 1 µF → 1 ms |
| Morse timing (PL 8) | dot 2 dits, dash 4, +2 letter, +4 word | "9" at 200 ms = 4.0 s |
| Voltage divider | V_mid = V_top × R_bot / (R_top + R_bot) | No current, no drop |
| CC detection | 5 × 5.1 / (22 + 5.1) ≈ 0.94 V | Power on only at 0.7–1.31 V |
| ADC reading | RES = N × Vin / Vref × 1023 | RES is a sum, not an average |
| ADC inverse | Vin = RES × Vref / (N × 1023) | 1023 = 2^10 − 1 |
| RTC tick | T = prescaler / 32768 s | 32768 = 2^15 |
| RTC period | T = (PER + 1) × prescaler / 32768 | Don't forget the +1 |
| Assembly loop | 1 + 2n + 2(n − 1) + 1 cycles | Last BRNE takes 1 cycle |
| Capacitor impedance | Xc = 1 / (2πfC) | Open at low f, wire at high f |
| Inductor impedance | XL = 2πfL | Wire at low f, open at high f |
| Cutoff frequency | fc = 1 / (2πRC) | 1 kΩ, 1 µF ≈ 159 Hz |
| Inverting amp | Av = −Rf / Rin | Negative sign |
| Non-inverting amp | Av = 1 + R1 / R2 | The extra 1 |
