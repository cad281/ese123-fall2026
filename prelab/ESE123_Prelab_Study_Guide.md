# ESE 123 Pre-lab Study Guide: From Pull-up Resistors to LC Filters

Covers Pre-labs 6, 7, 9, 10, 11 and 12, plus inductors and LC filters. Pre-labs 1–5 and 8 are not covered yet.

Each section explains the common-sense idea, the key formulas, and one worked example.

---

## 1. The Core Pattern: A Two-Element Voltage Divider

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

## 2. Pre-lab 12: USB-C CC Detection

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

## 3. Pre-lab 11: ADC, Multiplexer, and Multiple Measurements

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

## 4. Pre-lab 10: Crystal Oscillator and Real-Time Counter (RTC)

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

## 5. Pre-lab 9: Integer Math and Button Masking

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

## 6. Pre-lab 7: AVR Assembly, Bit Operations, and Loop Timing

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

## 7. Pre-lab 6: RC Filters and Op-Amps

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

## 8. Inductors and LC Filters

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

## 9. Formula Cheat Sheet

| Topic | Formula | Remember |
| --- | --- | --- |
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
