# ESE 123 · The project board, piece by piece

**Interactive page (diagrams, port simulator, 33-question quiz):** https://cad281.github.io/ese123-fall2026/board/

The Lab 8 schematic broken into small circuits: port bits → LEDs and digits, buttons and pull-ups, USB-C CC detection, the op-amp current sense, and the ADC inputs. Pin facts come from the course’s `functions.h` and the Lab 8/11/12 handouts.

## 1. How to read the big schematic (怎么看原理图)

The Lab 8 page is the **whole project board** on one sheet. Don't read it as one picture. Read it as **small circuits that share wires**. Each one starts at a pin of the microcontroller (the big box, **ATmega4809**) and ends at a part you can see or touch.

- **Find the chip pin name.** Inside the big box each pin is named like `PA5` = port A, bit 5. `P$38` next to it is the **package pin number** (the physical leg), not the bit.

- **Follow the green line** out of that pin. A **dot** means wires are joined. Lines that just cross without a dot are **not** connected.

- **Note every part you pass**: resistor packs (RP1, RP2), transistors (Q1–Q6), LEDs (D2–D9), switches (SW1–SW3).

- **Ask “what level turns it on?”** On this board almost everything is **active-low**: a **0** turns it on.

| Block | Parts | Chip pins | Turns on with | Lab |
|---|---|---|---|---|
| Digit enable (which digit) | Q1–Q4 2N3906 PNP, RP1 1 kΩ | PC4 (digit 1, left) · PC3 · PC2 · PC1 (digit 4, right) | 0 | 9 |
| Single LEDs enable | Q5 2N3906 PNP | PC0 | 0 | 8 |
| Segments / single LEDs | RP2 220 Ω, display D1, LEDs D2–D7 | PA7…PA0 | 0 | 8, 9 |
| Buttons | SW1 UP, SW2 OK, SW3 DOWN | PE0, PE1, PE2 (inputs) | pressed reads 0 | 9 |
| Alarm LED | D9 “ALR”, R16 1.1 kΩ | PE3 | **1** (active-high) | 10, 12 |
| Buzzer | LS1 | PF6 | toggle | 7, 10 |
| USB port power | Q6 p-MOSFET, R8, D8 “USB ON” + R14 | PC5 | 0 | 8 (solder), 11, 12 |
| USB current sense | R11 0.07 Ω, U2 op amp, R12 150 kΩ, R13 4.75 kΩ | AIN12 (ADC) | analog | 11 |
| Supply voltage sense | R6 59 kΩ, R7 150 kΩ | AIN13 (ADC) | analog | 11 |
| USB-C CC detect | J3, R9 22 kΩ, R10 22 kΩ | AIN14 (CC1), AIN15 (CC2) | analog | 11, 12 |
| Clock crystal | XTAL 32.768 kHz, C4 C5 10 pF | TOSC1/TOSC2 (PF0/PF1) | — | 10 |

Source: the course’s own `functions.h` (`#define dig1en 0b00010000` … `dig5en 0b00000001`, `USBfet 0b00100000`, `up/ok/down`, `alrLED`, `buzz`, ADC `MUXPOS`) and the Lab 8/11/12 handouts.

### Quiz

1. On the schematic, PA5 is labelled P$38. What is 38?
   - A) The bit number
   - B) The package pin number (physical leg of the chip)
   - C) The resistor value
   - D) The port address
   <details><summary>Answer</summary>The package pin number (physical leg of the chip) — PA5 means port A bit 5. P$38 is the leg number on the chip package.</details>
2. Two green lines cross with no dot. Are they connected?
   - A) Yes
   - B) No
   <details><summary>Answer</summary>No — Only a junction dot joins wires. A plain crossing is two separate wires.</details>
3. Which of these turns ON with a 1 instead of a 0?
   - A) A digit (PC1–PC4)
   - B) LEDs D2–D7
   - C) The ALR LED D9 on PE3
   - D) The USB port (PC5)
   <details><summary>Answer</summary>The ALR LED D9 on PE3 — PE3 drives D9 through R16 to ground, so a 1 lights it (functions.h uses PORTE_OUTSET = alrLED to turn it on).</details>
4. Which pin turns the USB port power on and off?
   - A) PC0
   - B) PC5
   - C) PE3
   - D) PA5
   <details><summary>Answer</summary>PC5 — USBfet = 0b00100000 = PC5, the gate of Q6.</details>

## 2. PORTC + PORTA: which LED or digit lights? (LED 和数码管：看哪个灯亮)

An LED on this board lights only when **both ends** let current through. Current flows **5 V → PNP transistor → LED → 220 Ω → PA pin**.

### Rule 1 · the PORTC bit must be 0

The transistors Q1–Q5 are **PNP (2N3906)**. The emitter sits at 5 V. When the PC pin is **0**, the base is pulled below the emitter (VEB ≈ 0.7 V) and the transistor turns **on**. When the PC pin is 1, base = emitter = 5 V, so it is **off**. That is the note in your margin: **PNP turns on with a low base, NPN with a high base.**

### Rule 2 · the PORTA bit must be 0

The other end of each LED goes through RP2 (220 Ω) to a PA pin. A **0** puts that pin at 0 V, so current can flow and the LED lights. A **1** puts it at 5 V: both ends at 5 V, no current, LED dark. This is called **active-low**.

| PORTC bit | name in functions.h | transistor | turns on (when 0) |
|---|---|---|---|
| PC5 | USBfet | Q6 (p-MOSFET) | USB port power |
| PC4 | dig1en | PNP | digit 1 (leftmost, thousands) |
| PC3 | dig2en | PNP | digit 2 |
| PC2 | dig3en | PNP | digit 3 |
| PC1 | dig4en | PNP | digit 4 (rightmost, ones) |
| PC0 | dig5en | **Q5** | the single LEDs D2–D7 (+ colon) |

| PORTA bit | segment on a digit | where |
|---|---|---|
| PA7 | **e** | bottom-left |
| PA6 | **f** | top-left |
| PA5 | **c** | bottom-right · D2 |
| PA4 | **d** | bottom · D3* |
| PA3 | **b** | top-right · D4* |
| PA2 | **a** | top · D5* |
| PA1 | **g** | middle · D6* |
| PA0 | **DP** | decimal point · D7* |

Segment letters come from the digit codes in `functions.h` (e.g. '1' = `0b11010111` → only bits 5 and 3 low → segments c and b). **D2 → PA5 (pin 38)** is given in Pre-lab 8. *The other single LEDs follow down the same port (D3 → PA4 … D7 → PA0) on our board; trace each one through RP2 on your schematic to confirm, since that table is a graded pre-lab question. PA6 and PA7 have no single LED.

PORTC_OUT**`

PORTA_OUT**`

### How to answer an exam question

- Write the value in binary, bit 7 on the left.
- For PORTC: find the bits that are **0** → those transistors are on.
- For PORTA: find the bits that are **0** → those LEDs/segments can light.
- Light = (its PC bit is 0) **and** (its PA bit is 0).

**Example (final review).** `PORTC_OUT = 0b11111110`, `PORTA_OUT = 0b11011111`. PORTC: only PC0 = 0 → Q5 on → single LEDs powered. PORTA: only bit 5 = 0 → PA5 → **D2** lights.

### Quiz

1. `PORTA_OUT = 0b11011111` and Q5 is on. Which LED lights?
   - A) D7
   - B) D2
   - C) All except D2
   - D) None
   <details><summary>Answer</summary>D2 — Only bit 5 is 0. PA5 goes to D2.</details>
2. `PORTC_OUT = 0b11101111`. Which transistor is on?
   - A) Q5 (single LEDs)
   - B) Digit 1 (leftmost)
   - C) Digit 4 (rightmost)
   - D) USB port
   <details><summary>Answer</summary>Digit 1 (leftmost) — Only bit 4 is 0. PC4 = dig1en, the leftmost digit.</details>
3. Digit 1 is enabled and `PORTA_OUT = 0b11010111`. What shows?
   - A) 1
   - B) 7
   - C) 0
   - D) 8
   <details><summary>Answer</summary>1 — Bits 5 and 3 are 0 → segments c and b, the two right-hand segments → “1”.</details>
4. You want all segments and the decimal point of digit 4 on. What do you write?
   - A) PORTC_OUT = 0b11111101; PORTA_OUT = 0b00000000;
   - B) PORTC_OUT = 0b00000010; PORTA_OUT = 0b11111111;
   - C) PORTC_OUT = 0b11111101; PORTA_OUT = 0b11111111;
   - D) PORTC_OUT = 0b00000010; PORTA_OUT = 0b00000000;
   <details><summary>Answer</summary>PORTC_OUT = 0b11111101; PORTA_OUT = 0b00000000; — Digit 4 = PC1 must be 0 (others 1). All segments: every PA bit 0.</details>
5. Q5 is a 2N3906. What turns it on?
   - A) PC0 = 1 (base high)
   - B) PC0 = 0 (base low)
   - C) PA0 = 0
   - D) It is always on
   <details><summary>Answer</summary>PC0 = 0 (base low) — PNP: base pulled below the 5 V emitter → on.</details>
6. Why are there 220 Ω resistors (RP2) in series with the LEDs?
   - A) To make the LEDs brighter
   - B) To limit the LED current so the LED and the pin are not damaged
   - C) To pull the pins up
   - D) To divide the voltage for the ADC
   <details><summary>Answer</summary>To limit the LED current so the LED and the pin are not damaged — Without them the only thing limiting current would be the LED and the pin, which would burn out.</details>
7. Estimate one segment's current: 5 V supply, transistor drop 0.2 V, LED drop 2.0 V, 220 Ω. Answer in mA.
   <details><summary>Answer</summary>12.7 mA — (5 − 0.2 − 2.0) / 220 = 0.0127 A = 12.7 mA.</details>
8. PORTC_OUT = 0b11110011 (two digits enabled) and PORTA_OUT shows “8”. What do you see?
   - A) Only digit 2 shows 8
   - B) Digits 2 and 3 both show 8
   - C) Nothing
   - D) Digits 1 and 4 show 8
   <details><summary>Answer</summary>Digits 2 and 3 both show 8 — PC3 and PC2 are 0 → digits 2 and 3 on. They share the same PA lines, so both show the same pattern. That&#x27;s why the code turns on one digit at a time (multiplexing).</details>

## 3. Buttons: pull-up resistor, pressed = 0 (按钮：上拉电阻，按下 = 0)

A **resistor** (电阻, not “register”) that connects a pin to **5 V** is a **pull-up**. One that connects a pin to **ground** is a **pull-down**. It gives the pin a **default** value when nothing else is driving it, while being weak enough (big resistance) that a button or device can easily override it.

- `PORTE_PIN0CTRL = 0b00001000;` turns on the chip’s **internal pull-up** on PE0 (same for PE1, PE2).

- Not pressed: no path to ground, the pull-up holds the pin at 5 V → `PORTE_IN` bit = **1**.

- Pressed: the switch connects the pin straight to ground → bit = **0**.

- So `if (PORTE_IN & 0b00000001)` is **true** when UP is **not** pressed. To test “pressed” use `if (!(PORTE_IN & 0b00000001))` or `== 0`.

| Button | Pin | mask (functions.h) |
|---|---|---|
| SW1 UP | PE0 | `up 0b00000001` |
| SW2 OK | PE1 | `ok 0b00000010` |
| SW3 DOWN | PE2 | `down 0b00000100` |

### Quiz

1. `PORTE_IN & 0b00000111` = `0b00000101`. Which button is pressed?
   - A) UP
   - B) OK
   - C) DOWN
   - D) None
   <details><summary>Answer</summary>OK — Bit 1 is the only 0 → PE1 → OK.</details>
2. `if (PORTE_IN & 0b00000100)` is true. That means…
   - A) DOWN is pressed
   - B) DOWN is not pressed
   - C) UP is pressed
   - D) OK is pressed
   <details><summary>Answer</summary>DOWN is not pressed — Bit 2 = 1 → the pull-up wins → DOWN not pressed.</details>
3. What is a pull-up resistor?
   - A) A resistor from a pin to 5 V that sets the default to 1
   - B) A resistor from a pin to ground that sets the default to 0
   - C) A register inside the CPU
   - D) A resistor that increases current
   <details><summary>Answer</summary>A resistor from a pin to 5 V that sets the default to 1 — Pull-up → to VDD → default 1. Pull-down → to GND → default 0.</details>
4. If you forget `PORTE_PIN0CTRL = 0b00001000`, the UP pin when not pressed is…
   - A) Always 1
   - B) Always 0
   - C) Floating: it can read 0 or 1 randomly
   - D) 5 V exactly
   <details><summary>Answer</summary>Floating: it can read 0 or 1 randomly — With nothing pulling it, an input pin floats and picks up noise.</details>

## 4. USB-C: CC1/CC2 pull-ups, 5 V, 0.94 V and 0.2 V (USB-C：CC1/CC2 上拉、5 V、0.94 V、0.2 V)

A USB-C plug has two **CC** (configuration channel) pins. Our board is the **source** (it gives power). It **pulls both CC lines up** to 5 V through **R9 and R10 = 22 kΩ** (called **Rp**). A phone, the **sink**, **pulls one CC line down** to ground through its own **Rd = 5.1 kΩ**. Pull-up and pull-down together form a **voltage divider**, and the ADC reads the middle point.

| What is on that CC line | Voltage the ADC sees | Why |
|---|---|---|
| Nothing (no cable, or the unused CC wire) | **≈ 5 V** | No current through 22 kΩ → no voltage drop → pin = VDD |
| A device: Rd 5.1 kΩ to ground | **≈ 0.94 V** | 5 × 5.1/(22 + 5.1) = 0.94 V |
| An active (e-marked) cable: Ra 1 kΩ | **≈ 0.2 V** | 5 × 1/(22 + 1) = 0.22 V |

- Read CC1 on **AIN14** and CC2 on **AIN15** (`ADC0_MUXPOS` = 14 or 15).

- **Device attached** if either one is between **0.7 V and 1.31 V** (the `connect()` window in Lab 12). Which one it is tells you which way the plug is flipped.

- Only then turn the port on: `PC5 = 0` → Q6 on → 5 V to VBUS, and D8 “USB ON” lights.

- Both ≈ 5 V → nothing connected → keep the port off (safety).

### Why 22 kΩ?

The value of Rp tells the phone how much current the source offers. 22 kΩ to 5 V means **1.5 A** (56 kΩ = default USB, 10 kΩ = 3 A).

### The final question: CC1 ≈ 1.03 V, CC2 ≈ 4.96 V

CC1 is inside the 0.7–1.31 V window → a device is pulling it down. CC2 is at the pull-up voltage → nothing on it (no Ra). So: a **chargeable device with a passive cable**. 1.03 V instead of 0.94 V is just real-world tolerance.

### Quiz

1. Rp = 22 kΩ to 5 V, device Rd = 5.1 kΩ. What voltage does the ADC read on that CC line? Answer in V.
   <details><summary>Answer</summary>0.941 V — 5 × 5.1/(22 + 5.1) = 0.941 V.</details>
2. Same 22 kΩ pull-up, but an active cable puts Ra = 1 kΩ on the other CC line. Its voltage? Answer in V.
   <details><summary>Answer</summary>0.217 V — 5 × 1/(22 + 1) = 0.217 V.</details>
3. CC1 = 4.98 V and CC2 = 4.97 V. What is connected?
   - A) A phone
   - B) Nothing (or a cable with nothing on the end)
   - C) An active cable only
   - D) A short circuit
   <details><summary>Answer</summary>Nothing (or a cable with nothing on the end) — Both lines sit at the pull-up voltage, so nothing is pulling them down.</details>
4. CC1 = 4.96 V, CC2 = 0.95 V. What should the program do?
   - A) Leave the port off
   - B) Turn the port on: device detected on CC2
   - C) Turn on only if CC1 is low
   - D) Show an error
   <details><summary>Answer</summary>Turn the port on: device detected on CC2 — 0.95 V is in the 0.7–1.31 V window. Either line counts; it just depends on how the plug was turned.</details>
5. Which side has the pull-down resistor Rd?
   - A) Our charger board (source)
   - B) The phone (sink)
   - C) Both
   - D) The cable always
   <details><summary>Answer</summary>The phone (sink) — Source pulls up (Rp), sink pulls down (Rd).</details>
6. A CC line reads 0.94 V. What 10-bit ADC code is that with Vref = 4.3 V? (whole number)
   <details><summary>Answer</summary>224 — 0.94/4.3 × 1023 = 223.6 → 224.</details>
7. To turn the USB port on you write…
   - A) PORTC_OUT bit 5 = 1
   - B) PORTC_OUT bit 5 = 0
   - C) PORTA_OUT bit 5 = 0
   - D) PORTE_OUT bit 3 = 1
   <details><summary>Answer</summary>PORTC_OUT bit 5 = 0 — Q6 is a p-MOSFET: gate low → on. Lab 11 uses PORTC_OUT = 0b11011111.</details>

## 5. Op amp U2: non-inverting current sense (运放 U2：同相放大，测电流)

Yes, this is a **non-inverting amplifier**. Your formula is right. Just use the right resistor names: the feedback resistor is **R12 = 150 kΩ** and the one to ground is **R13 = 4.75 kΩ**. (R10 is a USB pull-up, not part of the op amp.)

- The phone’s current I flows through the tiny shunt **R11 = 0.07 Ω**. Ohm’s law: V+ = I × 0.07 Ω. At 0.5 A that is only 35 mV, too small to measure well.

- The op amp amplifies it: **gain = 1 + R12/R13 = 1 + 150k/4.75k = 32.58**.

- Vout = I × 0.07 × 32.58 = **I × 2.28 Ω**. This “volts per amp” number is the **transimpedance**.

- Vout goes to **AIN12**. The code turns it back into amps: `transconductance = (4750/(150000+4750))/0.07`, i.e. I = Vout / 2.28.

|  | Non-inverting (this board) | Inverting |
|---|---|---|
| Input goes to | + input | through Rin to − input |
| Gain | **1 + Rf/Rg** | **−Rf/Rin** |
| Sign | same sign as input | flipped |
| Smallest gain | 1 | can be < 1 |

**Worked example.** Phone draws 0.5 A → V+ = 0.035 V → Vout = 0.035 × 32.58 = 1.14 V → ADC code = 1.14/4.3 × 1023 = 271.

### Quiz

1. Gain of U2 with R12 = 150 kΩ (feedback) and R13 = 4.75 kΩ (to ground)?
   <details><summary>Answer</summary>32.58 — 1 + 150/4.75 = 32.58.</details>
2. Current 0.5 A through R11 = 0.07 Ω. Op amp output? Answer in V.
   <details><summary>Answer</summary>1.140 V — 0.5 × 0.07 × 32.58 = 1.140 V.</details>
3. The op amp output reads 1.5 V. What is the USB current? Answer in A.
   <details><summary>Answer</summary>0.658 A — I = 1.5 / (0.07 × 32.58) = 1.5 / 2.281 = 0.658 A.</details>
4. Which is the correct gain formula for U2?
   - A) −R12/R13
   - B) 1 + R12/R13
   - C) 1 + R13/R12
   - D) R13/(R12 + R13)
   <details><summary>Answer</summary>1 + R12/R13 — Non-inverting: 1 + Rf/Rg, Rf = R12 (output to −), Rg = R13 (− to ground).</details>
5. Why not send the shunt voltage straight to the ADC?
   - A) It is too large
   - B) It is only tens of mV, a few ADC counts, so it would be very inaccurate
   - C) The ADC can't read DC
   - D) It is negative
   <details><summary>Answer</summary>It is only tens of mV, a few ADC counts, so it would be very inaccurate — 0.035 V is about 8 counts out of 1023. Amplifying ×32.6 uses much more of the ADC range.</details>
6. Inverting amplifier with Rf = 47 kΩ and Rin = 10 kΩ. Gain?
   <details><summary>Answer</summary>-4.7 — −47/10 = −4.7.</details>

## 6. AVDD divider R6/R7 and the ADC inputs (R6/R7 分压与 ADC 输入)

The ADC reference is **4.3 V**, so anything above 4.3 V just reads 1023. AVDD is about 5 V, so the board first divides it down: **V = AVDD × R7/(R6 + R7) = AVDD × 150/209**. The code multiplies back: `AVDD_volt_divider = (150000+59000)/150000`.

| ADC input | MUXPOS | Measures |
|---|---|---|
| AIN12 | 0b00001100 | USB current (op amp output) |
| AIN13 | 0b00001101 | AVDD through R6/R7 |
| AIN14 | 0b00001110 | CC1 |
| AIN15 | 0b00001111 | CC2 |

Formulas: **code = V / 4.3 × 1023** and **V = code / 1023 × 4.3**. Power shown in Lab 12 = AVDD × current.

### Quiz

1. AVDD = 5.00 V. Voltage at AIN13? Answer in V.
   <details><summary>Answer</summary>3.589 V — 5 × 150/(59 + 150) = 3.589 V.</details>
2. ADC code for 3.589 V (Vref 4.3 V, 10-bit)? Whole number.
   <details><summary>Answer</summary>854 — 3.589/4.3 × 1023 = 853.8 → 854.</details>
3. Why is the R6/R7 divider needed?
   - A) To make AVDD bigger
   - B) 5 V is above the 4.3 V reference, so it would read 1023 (saturate)
   - C) To filter noise only
   - D) To protect the buttons
   <details><summary>Answer</summary>5 V is above the 4.3 V reference, so it would read 1023 (saturate) — Dividing to 0.718 × AVDD keeps it under 4.3 V.</details>
4. `ADC0_MUXPOS = 0b00001110;` selects…
   - A) AIN12 current
   - B) AIN13 AVDD
   - C) AIN14 CC1
   - D) AIN15 CC2
   <details><summary>Answer</summary>AIN14 CC1 — 0b1110 = 14 → AIN14 = CC1. MUXPOS picks the input; it doesn&#x27;t start the conversion.</details>
![Annotated Lab 8 schematic](lab8-schematic-annotated.jpg)
