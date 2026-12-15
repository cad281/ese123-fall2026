# ESE 123 · The real schematic, one small piece at a time

**Interactive page with quizzes:** https://cad281.github.io/ese123-fall2026/board/schematic/

The Pre-lab 8 board schematic cut into 13 pieces. Each piece: the drawing, how to read it, why it's there, and a quiz.

![Map](img/overview.png)

## 1. Power in: J1, VDD and the big capacitors

Where the 5 V for the whole board comes in, and the capacitors that keep it steady.

![Piece 1](img/power.png)

1. **J1** (PJ-037A) is the power jack. Pin 1 goes to the **VDD** net (5 V), pin 2 to **GND**.
2. Every wire marked VDD is the same 5 V node, even when the wire isn't drawn all the way (the long horizontal line on top).
3. **C1 10 µF, C2 470 µF, C6 100 nF** sit between VDD and GND. C2 has a **+** mark: it is polarised (electrolytic), so its long lead goes to +.
4. **R17 240 Ω** and **C8 470 mF** (0.47 F, a **super capacitor**) are in series from VDD to GND. **TP4** is a test point between them.

**Why:** Capacitors store charge. When something suddenly draws current (the display switching, the USB port turning on) they supply it for a moment, so VDD doesn't dip. Big ones (470 µF) handle slow dips, small ones (100 nF) handle fast spikes. The super capacitor holds enough charge to keep the clock (Lab 10/12) running through a short power cut; R17 limits the current that charges it.

**Remember:** τ for the super cap = R17 × C8 = 240 × 0.47 = 113 s · Polarised parts: C2 and C8 (marked +)

**Quiz**

1. Which capacitor is the super capacitor? (A) C1 10 µF / (B) C6 100 nF / (C) C8 470 mF / (D) C2 470 µF
   <details><summary>Answer</summary>C8 470 mF: 470 mF = 0.47 F, about 1000× bigger than C2.</details>
2. Time constant of R17 (240 Ω) charging C8 (0.47 F)? Answer in s.
   <details><summary>Answer</summary>112.8 s: τ = RC = 240 × 0.47 = 112.8 s, so it takes several minutes (≈5τ) to charge fully.</details>
3. Why is there a 100 nF capacitor right next to the 470 µF one? (A) They are the same, it's a spare / (B) Small caps react to fast spikes, big caps to slow dips / (C) To make a filter for the ADC / (D) To store the program
   <details><summary>Answer</summary>Small caps react to fast spikes, big caps to slow dips: Different sizes cover different speeds of disturbance.</details>

## 2. AVDD filter and the R6/R7 divider (ADC input AIN13)

A clean supply for the analog parts, and a divider so the ADC can measure that supply.

![Piece 2](img/avdd.png)

1. **L1** (inductor) goes from VDD to **AVDD**, and **C3 100 nF** goes from AVDD to GND. L + C form a low-pass filter: digital noise on VDD is blocked, AVDD is quiet.
2. **R6 59 kΩ** (top) and **R7 150 kΩ** (bottom) divide AVDD. The middle point is test point **TP2**.
3. TP2 goes to **PF3/AIN13** on the chip. **C9 1 nF** across R7 smooths the reading.
4. V(TP2) = AVDD × R7/(R6 + R7) = AVDD × 150/209 = 0.718 × AVDD.

**Why:** The ADC reference is 4.3 V. 5 V would read 1023 (maxed out), so the board divides it to about 3.6 V first, and the program multiplies back by 209/150.

**Remember:** 5.00 V → TP2 = 3.589 V → ADC code 854 · Divider: Vout = Vin × R_bottom / (R_top + R_bottom)

**Quiz**

1. AVDD = 4.9 V. Voltage at TP2? Answer in V.
   <details><summary>Answer</summary>3.517 V: 4.9 × 150/209 = 3.517 V.</details>
2. What do L1 and C3 do? (A) Amplify AVDD / (B) Filter noise so AVDD is a clean supply for the analog circuits / (C) Store the clock time / (D) Detect USB devices
   <details><summary>Answer</summary>Filter noise so AVDD is a clean supply for the analog circuits: An inductor blocks fast changes, the capacitor shunts them to ground: a low-pass filter.</details>

## 3. The TP1 resistor network (Lab 3)

The resistors you solder and solve in Lab 3: two in parallel on top, three in parallel on the bottom.

![Piece 3](img/tp1.png)

1. The top wire is **VDD** (5 V). **R1** and **R2** both go from VDD to the TP1 node: they are in **parallel**.
2. **R3, R4, R5** all go from the TP1 node to GND: also in parallel.
3. So it is just a voltage divider: Rtop = R1 ∥ R2, Rbottom = R3 ∥ R4 ∥ R5.
4. Lab 3 values: R1 9.1 kΩ, R2 13 kΩ, R3 22 kΩ, R4 18 kΩ, R5 27 kΩ.

**Why:** It is a hands-on check of series/parallel rules: you predict TP1 by hand, simulate it in LTspice, then measure it with the DMM.

**Remember:** R1∥R2 = 5.353 kΩ · R3∥R4∥R5 = 7.244 kΩ · TP1 = 5 × 7.244/(5.353 + 7.244) = 2.875 V

**Quiz**

1. R1 = 9.1 kΩ ∥ R2 = 13 kΩ. Combined? Answer in kΩ.
   <details><summary>Answer</summary>5.353 kΩ: 9.1 × 13/(9.1 + 13) = 5.353 kΩ.</details>
2. With R_top = 5.353 kΩ and R_bottom = 7.244 kΩ from 5 V, what is TP1? Answer in V.
   <details><summary>Answer</summary>2.875 V: 5 × 7.244/12.597 = 2.875 V.</details>
3. Why are R3, R4, R5 in parallel? (A) They are in a row / (B) All three connect between the same two nodes: TP1 and GND / (C) They carry the same current / (D) They have the same value
   <details><summary>Answer</summary>All three connect between the same two nodes: TP1 and GND: Parallel = same two nodes = same voltage.</details>

## 4. The microcontroller U1: pin names vs pin numbers

The ATmega4809. Every other piece starts or ends at one of these pins.

![Piece 4](img/mcu.png)

1. Inside the box: the pin's **name**, like **PA5** = port A, bit 5. Outside: **P$38** = physical leg number 38.
2. Left side: **PC0–PC5** (digit and USB switches), **PD0–PD7** (test points), **AVDD**, **PE0, PE1** (buttons).
3. Right side: **PA7–PA0** (segments / LEDs), **UPDI** (programming), **PF6** (buzzer), **PF5–PF2 = AIN15–AIN12** (ADC), **PF1/PF0 = TOSC** (crystal), **PE3** (alarm LED), **PE2** (DOWN).
4. Some pins have two names, like **PF4/AIN14**: the same leg can be a digital pin or an ADC input.

**Why:** Your code uses the names (PORTA, bit 5). The schematic and the circuit board use the numbers. You need both to trace a wire.

**Remember:** PA5 = P$38 (given in Pre-lab 8) · AIN12 current · AIN13 AVDD · AIN14 CC1 · AIN15 CC2 · PF0/PF1 = TOSC1/2 → crystal

**Quiz**

1. Which pin is CC1 measured on? (A) PF2/AIN12 / (B) PF3/AIN13 / (C) PF4/AIN14 / (D) PF5/AIN15
   <details><summary>Answer</summary>PF4/AIN14: AIN14 = PF4 = CC1 (ADC0_MUXPOS = 14).</details>
2. P$38 is… (A) Port A bit 38 / (B) The 38th leg of the chip package, which is PA5 / (C) A 38 Ω resistor / (D) The 38th line of code
   <details><summary>Answer</summary>The 38th leg of the chip package, which is PA5: P$ numbers are physical pins.</details>
3. Which pins does the crystal connect to? (A) PA0/PA1 / (B) PF0/TOSC1 and PF1/TOSC2 / (C) PE0/PE1 / (D) UPDI
   <details><summary>Answer</summary>PF0/TOSC1 and PF1/TOSC2: TOSC = timer oscillator pins for the 32.768 kHz crystal.</details>

## 5. J2 programming header, R15 and the CLK test point

Where the Snap programmer plugs in to load your code.

![Piece 5](img/prog.png)

1. **J2** has 3 pins: **P2 → VDD**, **P3 → GND**, **P4 → UPDI** (P$30).
2. **R15 1.1 kΩ** goes from VDD to the UPDI line: a **pull-up**, so UPDI sits at 1 when no programmer is talking.
3. **CLK** is a test point on the PA7 wire, handy for probing with the scope.

**Why:** UPDI is a one-wire programming and debugging interface. MPLAB → Snap → J2 → UPDI writes your machine code into flash, and the debugger (Lab 8) uses the same wire.

**Remember:** Pull-up = resistor to VDD → default 1

**Quiz**

1. Which J2 pin carries the programming signal? (A) P2 / (B) P3 / (C) P4 (UPDI) / (D) None
   <details><summary>Answer</summary>P4 (UPDI): P4 goes to UPDI, P$30.</details>
2. R15 connects UPDI to VDD. What kind of resistor is that? (A) Pull-down / (B) Pull-up / (C) Current-limiting for an LED / (D) Feedback
   <details><summary>Answer</summary>Pull-up: To VDD = pull-up.</details>

## 6. Q1–Q5: the PNP switches and RP1

Five 2N3906 PNP transistors. Each one switches 5 V onto one group of LEDs.

![Piece 6](img/pnp.png)

1. Every emitter (the pin with the arrow) is on the **VDD** line at the top.
2. Each base goes through one resistor of **RP1** (a pack of five **1 kΩ** resistors) to a PORTC pin.
3. The collector (bottom) goes to the **common anode** of one digit, or for **Q5**, to the LEDs D2–D7.
4. PORTC pin = 0 → base below emitter → transistor **ON**. PORTC pin = 1 → OFF.

**Why:** One port pin can't supply the current for eight LEDs at once. The transistor does the heavy lifting, and the pin only supplies a small base current (limited by the 1 kΩ).

**Remember:** PC4 → digit 1 (left) · PC3 → 2 · PC2 → 3 · PC1 → 4 (right) · PC0 → Q5 → D2–D7 · PNP: ON when base is low

**Quiz**

1. Q5 drives which LEDs? (A) Digit 1 / (B) The ALR LED / (C) D2–D7 / (D) The USB LED
   <details><summary>Answer</summary>D2–D7: Q5&#x27;s collector feeds the anodes of D2–D7.</details>
2. Why is there a 1 kΩ resistor in each base? (A) To limit base current from the port pin / (B) To make a voltage divider for the ADC / (C) To pull the base up / (D) Decoration
   <details><summary>Answer</summary>To limit base current from the port pin: Without it the base–emitter junction would draw too much current from the pin.</details>
3. PORTC_OUT = 0b11111110. Which transistor is on? (A) Q1 / (B) Q4 / (C) Q5 / (D) All
   <details><summary>Answer</summary>Q5: Only PC0 is 0, and PC0 drives Q5.</details>

## 7. D1 display, LEDs D2–D7 and RP2

The four-digit display, the six single LEDs, and the 220 Ω resistors that limit their current.

![Piece 7](img/display.png)

1. **RP2** is a pack of eight **220 Ω** resistors. Left pins 1–8 come from **PA7…PA0** (pin 1 = PA7 … pin 8 = PA0).
2. Right pins 16…9 go to the display's segment pins **and** to the single LEDs. One PA line feeds a segment of every digit and one single LED.
3. Single LEDs are labelled **S5…S0** (the seconds bits): **D2 = S5 on PA5**, D3 = S4 on PA4, D4 = S3 on PA3, D5 = S2 on PA2, D6 = S1 on PA1, D7 = S0 on PA0.
4. Display anode pins **AN1–AN4** come from the transistors (P$14, P$11, P$9, P$7). **ANC** (P$10) is the colon.
5. Segment rule on this board: PA7 = e, PA6 = f, PA5 = c, PA4 = d, PA3 = b, PA2 = a, PA1 = g, PA0 = DP.

**Why:** Sharing PA lines saves pins: 8 PA lines + 5 enables run 32 segments + 6 LEDs. The trick is to switch on only one group (one transistor) at a time and cycle fast. That is **multiplexing**.

**Remember:** LED lights when its transistor is on (PC bit 0) AND its PA bit is 0 · LED current ≈ (5 − 0.2 − 2.0)/220 ≈ 13 mA

**Quiz**

1. D2 is on which port bit? (A) PA0 / (B) PA2 / (C) PA5 / (D) PC5
   <details><summary>Answer</summary>PA5: D2 = S5 → PA5 (pin 38).</details>
2. PA0 is shared by… (A) Segment a and D2 / (B) The decimal point (DP) and D7 / (C) Segment g and D6 / (D) Nothing
   <details><summary>Answer</summary>The decimal point (DP) and D7: RP2 row 8 feeds DP on the display and D7 (S0).</details>
3. Why 220 Ω in series with each segment? (A) To limit LED current / (B) To pull the pin up / (C) To divide the voltage for the ADC / (D) To filter noise
   <details><summary>Answer</summary>To limit LED current: An LED with no series resistor would draw too much current and burn.</details>

## 8. Q6: the USB power switch (p-MOSFET) and R8

Turns the 5 V to the USB-C port on or off.

![Piece 8](img/q6.png)

1. **Q6** (AOI21357) is a **p-channel MOSFET**. Pin 3 (source) is on VDD, pin 2 (drain) goes to **VBUS** of the USB-C socket.
2. Pin 1 (gate, the little circle) connects through **R8 240 Ω** to **PC5**.
3. PC5 = 0 → gate pulled below source → Q6 **ON** → the phone gets 5 V. PC5 = 1 → OFF.

**Why:** The program should only power the port when it has detected a real device (Lab 12). R8 limits the current into the gate, and the Lab 12 code switches the gate on gradually so the port doesn't start with a big current spike.

**Remember:** PORTC_OUT = 0b11011111 → port on, all display transistors off

**Quiz**

1. Q6 is a p-MOSFET. What turns it on? (A) PC5 = 1 / (B) PC5 = 0 / (C) PA5 = 0 / (D) CC1 = 5 V
   <details><summary>Answer</summary>PC5 = 0: p-channel: gate low relative to the source → on.</details>
2. Where does Q6's drain go? (A) GND / (B) VBUS of the USB-C socket / (C) The ADC / (D) The buzzer
   <details><summary>Answer</summary>VBUS of the USB-C socket: It feeds VBUS, the power pin of the port.</details>

## 9. J3 USB-C socket and the CC pull-ups R9, R10

The USB-C socket and the two 22 kΩ resistors that let the board detect a phone.

![Piece 9](img/cc.png)

1. **J3** pins: GND, VBUS (twice), **CC1**, **CC2**, DP/DN (data, only looped to each other here), SHIELDS to GND.
2. **R9 22 kΩ**: from VDD to **CC1**. **R10 22 kΩ**: from VDD to **CC2**. These are **pull-up** resistors (called **Rp**).
3. CC1 also goes to **AIN14** and CC2 to **AIN15**, so the ADC can measure them.
4. A phone has a **5.1 kΩ pull-down (Rd)** on one CC line. With the 22 kΩ pull-up that makes a divider: 5 × 5.1/27.1 = **0.94 V**.
5. Nothing on a CC line → no current → it reads the full **5 V**. An active cable has **Ra = 1 kΩ** → 5 × 1/23 ≈ **0.22 V**.

**Why:** This is how USB-C chargers know a device is plugged in, and which way round the plug is, before they turn on VBUS. 22 kΩ to 5 V also tells the phone “I can give 1.5 A”.

**Remember:** Nothing: 5 V · Device (Rd 5.1k): 0.94 V · Active cable (Ra 1k): 0.22 V · Device detected if 0.7 V < CC < 1.31 V

**Quiz**

1. Pull-up 22 kΩ to 5 V, pull-down 5.1 kΩ. CC voltage? Answer in V.
   <details><summary>Answer</summary>0.941 V: 5 × 5.1/(22 + 5.1) = 0.941 V.</details>
2. CC1 = 5.0 V and CC2 = 5.0 V. What's plugged in? (A) A phone / (B) Nothing / (C) An active cable / (D) Two phones
   <details><summary>Answer</summary>Nothing: Nothing pulls either line down.</details>
3. R9 and R10 are… (A) Pull-downs inside the phone / (B) Pull-ups on our board (the source) / (C) Current-sense resistors / (D) LED resistors
   <details><summary>Answer</summary>Pull-ups on our board (the source): Source = pull-up Rp; sink = pull-down Rd.</details>

## 10. R14 and D8: the “USB ON” light

An indicator LED that lights whenever the USB port has power.

![Piece 10](img/usbled.png)

1. **R14 1.1 kΩ** goes from **VBUS** (after Q6) to **D8**, then to GND.
2. When Q6 is on, VBUS = 5 V and current flows: D8 lights. When Q6 is off, VBUS = 0 V: D8 is dark.

**Why:** It's a safety check: the handout asks you to make sure D8 is off when nothing is plugged in.

**Remember:** I ≈ (5 − 2)/1100 ≈ 2.7 mA (dim but visible)

**Quiz**

1. D8 is on but no phone is connected. What's wrong? (A) Nothing / (B) PC5 is 0 (Q6 on) without a device / (C) PA5 is 0 / (D) R9 is missing
   <details><summary>Answer</summary>PC5 is 0 (Q6 on) without a device: D8 follows VBUS, so the program turned the port on without detecting a device.</details>
2. LED current with 5 V, LED drop 2 V and R14 = 1.1 kΩ? Answer in mA.
   <details><summary>Answer</summary>2.73 mA: (5 − 2)/1100 = 2.73 mA.</details>

## 11. SW1–SW3 buttons, D9 alarm LED and the buzzer LS1

Inputs (three buttons) and two outputs (a light and a sound).

![Piece 11](img/buttons.png)

1. **SW1 UP** → PE0, **SW2 OK** → PE1, **SW3 DOWN** → PE2. The other side of each switch goes to **GND**.
2. There is no resistor drawn: the pull-up is **inside the chip** (`PORTE_PINnCTRL = 0b00001000`). Not pressed → 1, pressed → **0**.
3. **PE3** → test point **ALR** → **R16 1.1 kΩ** → **D9** “ALR_ON” → GND. A **1** on PE3 lights it (active-high, unlike the display).
4. **LS1** (buzzer, + and − marked) is driven from **PF6** (BUZ test point).

**Why:** Buttons need a defined level when not pressed, or the pin floats. Using the built-in pull-up saves three resistors.

**Remember:** Pressed = 0 · PE3 = 1 → D9 on · PF6 toggling → buzzer sound

**Quiz**

1. SW3 (DOWN) is pressed. Which bit of PORTE_IN is 0? (A) bit 0 / (B) bit 1 / (C) bit 2 / (D) bit 3
   <details><summary>Answer</summary>bit 2: DOWN = PE2.</details>
2. Why don't you see pull-up resistors next to the switches? (A) They're not needed / (B) They are inside the ATmega4809, turned on in software / (C) They're on the back of the board / (D) The switches have them built in
   <details><summary>Answer</summary>They are inside the ATmega4809, turned on in software: PINnCTRL bit 3 (PULLUPEN) enables the internal pull-up.</details>
3. To turn the alarm LED D9 on you write… (A) PORTE_OUT bit 3 = 0 / (B) PORTE_OUT bit 3 = 1 / (C) PORTA_OUT = 0 / (D) PORTC_OUT bit 3 = 0
   <details><summary>Answer</summary>PORTE_OUT bit 3 = 1: D9 goes from PE3 through R16 to ground: a high pin pushes current through it.</details>

## 12. X1 crystal with C4 and C5

The 32.768 kHz watch crystal that keeps the real-time clock accurate.

![Piece 12](img/crystal.png)

1. **X1** sits between **PF0/TOSC1** and **PF1/TOSC2**.
2. **C4** and **C5** (10 pF each) go from each crystal pin to GND. They are the load capacitors the crystal needs to oscillate at exactly its rated frequency.

**Why:** 32,768 = 215, so a 15-bit counter overflows exactly once per second. A crystal is accurate to a few parts per million (about ±1.7 s/day at 20 ppm).

**Remember:** 32,768 Hz = 2^15 · 20 ppm × 86,400 s/day = 1.73 s/day

**Quiz**

1. How many ticks per second does the crystal give? (whole number)
   <details><summary>Answer</summary>32768: 32.768 kHz = 32,768 = 2^15.</details>
2. What are C4 and C5 for? (A) Power supply filtering / (B) Load capacitors so the crystal oscillates at the right frequency / (C) To block DC from the ADC / (D) To store the time
   <details><summary>Answer</summary>Load capacitors so the crystal oscillates at the right frequency: Crystals are specified with a load capacitance.</details>

## 13. U2 op amp: the current sensor (R11, R12, R13, C7)

Turns the phone's charging current into a voltage the ADC can read.

![Piece 13](img/opamp.png)

1. The current returning from the USB port flows through **R11 = 0.07 Ω** to GND. Ohm's law: V = I × 0.07.
2. That small voltage goes to the **+ input** (pin 3) of **U2 (MCP6V26)**.
3. The output (pin 6, **XIMP_OUT**, test point **XTP**) goes back to the **− input** (pin 2) through **R12 150 kΩ**. That is the **feedback resistor**.
4. From the − input, **R13 4.75 kΩ** goes to GND. **TP3** lets you probe the − input.
5. **C7 100 nF** is in parallel with R12: it smooths out fast noise.
6. Gain = **1 + R12/R13 = 32.58**. Vout = I × 0.07 × 32.58 = **I × 2.28 Ω** → AIN12.

**Why:** A non-inverting amplifier with a shunt resistor is a **transimpedance** (current-to-voltage) amplifier. The shunt must be tiny so it doesn't steal voltage from the phone; the op amp makes its tiny voltage big enough to measure.

**Remember:** Gain = 1 + 150k/4.75k = 32.58 · Vout = I × 2.28 Ω · C7 ∥ R12 corner: 1/(2π·150k·100n) ≈ 10.6 Hz

**Quiz**

1. Charging current 0.8 A. Op amp output? Answer in V.
   <details><summary>Answer</summary>1.824 V: 0.8 × 0.07 × 32.58 = 1.824 V.</details>
2. Which resistor is the feedback resistor? (A) R11 / (B) R12 / (C) R13 / (D) R9
   <details><summary>Answer</summary>R12: R12 connects the output back to the − input.</details>
3. If R13 were changed to 15 kΩ, the gain would… (A) Go up / (B) Go down (to 1 + 150/15 = 11) / (C) Stay the same / (D) Become negative
   <details><summary>Answer</summary>Go down (to 1 + 150/15 = 11): Bigger R13 means a bigger share of Vout is fed back, so less gain.</details>

## What is a feedback resistor?

**Feedback** means connecting a circuit's **output back to its input**, so the circuit can check its own result and correct it. In an op amp the **feedback resistor** (Rf) is the one that connects the **output** to the **− (inverting) input**. On our board that is **R12 = 150 kΩ**.


- **An op amp on its own is huge-gain and useless.** Its gain is about 100,000: the tiniest difference between + and − slams the output to a rail (that's a comparator).

- **Feedback makes it behave.** R12 and R13 form a voltage divider from the output: V− = Vout × R13/(R12 + R13). So the − input sees a **sample of the output**.

- **The op amp adjusts the output until V− = V+**. If Vout is too low, V− < V+ and the op amp pushes Vout up; too high, it pulls it down. It settles where the two inputs are equal.

- **Solve it:** Vout × R13/(R12 + R13) = V+ → **Vout = V+ × (1 + R12/R13)**. That's the non-inverting gain.

- **Feedback is negative** because it goes to the − input: it works against any change, like a thermostat. Negative feedback = stable, predictable gain set only by the resistors.
