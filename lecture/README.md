# ESE 123 Lecture notes

**Interactive page:** https://cad281.github.io/ese123-fall2026/lecture/

Every ESE 123 lecture in plain words, with class slides, worked examples and a quiz. Images are in [img/](img/).

| # | Lecture | Labs |
|---|---|---|
| 1 | [Units, forces, voltage, current & power](#1-units-forces-voltage-current--power) | [Lab 1](https://cad281.github.io/ese123-lab1/) |
| 2 | [Prefixes, ground & current direction](#2-prefixes-ground--current-direction) | [Lab 1](https://cad281.github.io/ese123-lab1/), [Lab 2](https://cad281.github.io/ese123-lab2/) |
| 3 | [Ohm’s law, sign conventions & resistor power](#3-ohms-law-sign-conventions--resistor-power) | [Lab 1](https://cad281.github.io/ese123-lab1/), [Lab 2](https://cad281.github.io/ese123-lab2/) |
| 4 | [Colour code, power rating, derating & standard values](#4-colour-code-power-rating-derating--standard-values) | [Lab 1](https://cad281.github.io/ese123-lab1/), [Lab 3](https://cad281.github.io/ese123-lab3/) |
| 5 | [Real sources: constant voltage / constant current](#5-real-sources-constant-voltage--constant-current) | [Lab 1](https://cad281.github.io/ese123-lab1/) |
| 6 | [Lumped circuits & Kirchhoff’s voltage law](#6-lumped-circuits--kirchhoffs-voltage-law) | [Lab 2](https://cad281.github.io/ese123-lab2/), [Lab 3](https://cad281.github.io/ese123-lab3/) |
| 7 | [KCL, series & parallel, voltage divider](#7-kcl-series--parallel-voltage-divider) | [Lab 2](https://cad281.github.io/ese123-lab2/), [Lab 3](https://cad281.github.io/ese123-lab3/) |
| 8 | [Voltmeters, ammeters, ohmmeters & the DMM](#8-voltmeters-ammeters-ohmmeters--the-dmm) | [Lab 2](https://cad281.github.io/ese123-lab2/) |
| 9 | [Circuit practice & SPICE simulation](#9-circuit-practice--spice-simulation) | [Lab 3](https://cad281.github.io/ese123-lab3/) |
| 10 | [Signals: DC, periodic waves & RMS](#10-signals-dc-periodic-waves--rms) | [Lab 4](https://cad281.github.io/ese123-lab4/), [Lab 5](https://cad281.github.io/ese123-lab5/) |
| 11 | [Oscilloscope, probe grounding, triggering & the function generator](#11-oscilloscope-probe-grounding-triggering--the-function-generator) | [Lab 4](https://cad281.github.io/ese123-lab4/), [Lab 5](https://cad281.github.io/ese123-lab5/) |
| 12 | [Capacitors](#12-capacitors) | [Lab 5](https://cad281.github.io/ese123-lab5/), [Lab 12](https://cad281.github.io/ese123-lab12/) |
| 13 | [Op amps: VCVS, inverting, non-inverting, transimpedance](#13-op-amps-vcvs-inverting-non-inverting-transimpedance) | [Lab 6](https://cad281.github.io/ese123-lab6/), [Lab 11](https://cad281.github.io/ese123-lab11/) |
| 14 | [Analog vs digital & number systems](#14-analog-vs-digital--number-systems) | [Lab 7](https://cad281.github.io/ese123-lab7/), [Lab 8](https://cad281.github.io/ese123-lab8/), [Lab 9](https://cad281.github.io/ese123-lab9/) |
| 15 | [Microcontrollers, the ALU & assembly language](#15-microcontrollers-the-alu--assembly-language) | [Lab 7](https://cad281.github.io/ese123-lab7/) |
| 16 | [Ports & C, Morse, LED drivers, ESD & electrical safety](#16-ports--c-morse-led-drivers-esd--electrical-safety) | [Lab 8](https://cad281.github.io/ese123-lab8/) |
| 17 | [Switches, bit masks, if statements & the multiplexed display](#17-switches-bit-masks-if-statements--the-multiplexed-display) | [Lab 9](https://cad281.github.io/ese123-lab9/) |
| 18 | [Timing: oscillators, the real-time counter & seconds display](#18-timing-oscillators-the-real-time-counter--seconds-display) | [Lab 10](https://cad281.github.io/ese123-lab10/) |
| 19 | [The ADC, functions & measuring energy](#19-the-adc-functions--measuring-energy) | [Lab 11](https://cad281.github.io/ese123-lab11/), [Lab 12](https://cad281.github.io/ese123-lab12/) |
| 20 | [USB, USB-C charging, do/while, XOR & the complete code](#20-usb-usb-c-charging-dowhile-xor--the-complete-code) | [Lab 12](https://cad281.github.io/ese123-lab12/), [Lab 11](https://cad281.github.io/ese123-lab11/) |
| 21 | [Extra: electric fields in gases & plasma](#21-extra-electric-fields-in-gases--plasma) |  |

## 1. Units, forces, voltage, current & power

*Lecture 1 · 8/26*

Electrical engineering starts with one idea: charges push and pull on each other. Moving a charge against that push takes work. Voltage is that work per coulomb, current is how many coulombs pass per second, and power is voltage × current. Everything else in ESE 123 is built on these three.

**Step by step**

1. The SI base units. Everything is built from seven: metre, kilogram, second, ampere (charge flow), kelvin (absolute temperature: 0 K is absolute zero), mole and candela (how bright light looks to people).
2. Four forces of nature. The strong force holds the nucleus (quarks) together; the weak force controls radioactive decay; gravity holds planets together but is extremely weak; the electromagnetic force holds atoms and molecules together and is the basis of all electrical engineering.
3. Coulomb’s law vs gravity. F = q₁q₂/(4πε₀d²) for charges and F = G·m₁m₂/d² for masses. Same shape, but for two electrons the electric force is about 10⁴² times bigger. Mass is always positive (only attracts); charge can be + or − (like charges repel, opposite charges attract).
4. Work → voltage. Lifting a mass m by height h stores energy W = m·g·h, so g·h is “work per kilogram”. Pushing a charge q stores W = V·q, so V is work per coulomb: 1 V = 1 J/C. Voltage is the “pressure” that pushes current.
5. Typical voltages: AA battery 1.5 V, wall outlet 120 V (rms), high-voltage transmission line ~500 kV.
6. Power = work per time. Carrying an anvil up a hill slowly and catching it when it falls involve the same energy, but catching takes milliseconds, so the power is huge. 1 W = 1 J/s. Current is charge per time: 1 A = 1 C/s. Multiply: V × I = (J/C)·(C/s) = J/s = W.
7. Why we measure V and I. Energy and power are hard to measure directly in a circuit, so we measure voltage and current, multiply them to get power, and add power over time to get energy (you do exactly this in Lab 12).

![Gravitational force: F = G·m₁m₂/d², with G = 6.67×10⁻¹¹ N·m²/kg².](img/image40.jpg)
![Electrostatic force between two charges 53 pm apart: about 8.24×10⁻⁸ N, compared with 3.63×10⁻⁴⁷ N of gravity.](img/image24.jpg)
![Electrostatic vs gravity: the energy a 1.5 V battery gives one electron.](img/image57.jpg)

**Example: Battery energy vs gravity for one electron**

```
Electric: E = V·q = 1.5 V × 1.602×10⁻¹⁹ C
= 2.40×10⁻¹⁹ J
Gravity: E = m·g·h = 9.109×10⁻³¹ kg × 9.8 m/s² × 0.05 m
= 4.46×10⁻³¹ J
→ The battery gives the electron about 10¹¹ times more energy than lifting it 5 cm.
```

**Quiz**

1. One volt equals…
   - a) one joule per second
   - b) one joule per coulomb
   - c) one coulomb per second
   - d) one watt per ampere per second

   <details><summary>Answer</summary>b) one joule per coulomb. Voltage is work (energy) per unit charge: 1 V = 1 J/C.</details>

2. A device draws 0.5 A from a 12 V supply. What power does it use?
   - a) 24 W
   - b) 6 W
   - c) 12.5 W
   - d) 0.04 W

   <details><summary>Answer</summary>b) 6 W. P = V·I = 12 × 0.5 = 6 W.</details>

3. Which force is the basis of all electrical engineering?
   - a) Gravitational
   - b) Strong
   - c) Weak
   - d) Electromagnetic

   <details><summary>Answer</summary>d) Electromagnetic. The electromagnetic force acts between charges; circuits, radio and computers all rely on it.</details>

4. A phone charger delivers 5 W for 1 hour. How much energy is that?
   - a) 5 J
   - b) 300 J
   - c) 18 000 J
   - d) 3 600 J

   <details><summary>Answer</summary>c) 18 000 J. E = P·t = 5 W × 3600 s = 18 000 J (18 kJ = 5 Wh).</details>


## 2. Prefixes, ground & current direction

*Lecture 2 · 8/28*

Before measuring anything you need a reference. Heights are measured from sea level; voltages are measured from ground. And every current needs a reference direction (an arrow) so a negative answer has a meaning.

**Step by step**

1. Learn the prefixes (you’ll use them in every lab): G = 10⁹, M = 10⁶, k = 10³, m = 10⁻³, µ = 10⁻⁶, n = 10⁻⁹, p = 10⁻¹², f = 10⁻¹⁵. Example: 4.7 kΩ = 4700 Ω, 330 µA = 0.000330 A.
2. Height needs a reference. A window 12 m above the street: h(window rel. street) = +12 m, h(street rel. window) = −12 m. The sign says “above” or “below”.
3. Ground is the electrical sea level. Electrons move until the planet is (nearly) one potential, so the earth is a good-enough equipotential reference. Buildings drive a metal rod into the earth and wire it to the round pin of every outlet.
4. Current reference arrow. Draw an arrow for the current. If the answer comes out negative, the real current flows the other way.
5. Conventional current is the direction positive charges would move. In wires, electrons (negative) actually move the opposite way, so the arrow points opposite to electron motion.
6. Safety in the power system. The ground pin on a plug is longer: it connects first and disconnects last. On utility poles the top wire is a ground wire that carries lightning strikes down the pole.

![Conventional current (positive charges, left) vs electron current (right): same circuit, opposite arrows.](img/image1.jpg)
![Plug: power, neutral and the longer ground pin.](img/image174.jpg)
![Back of a bench instrument: the ground connection is tied to the chassis.](img/image151.jpg)
![Water analogy: flow is proportional to height (pressure), like current to voltage.](img/image80.jpg)

**Example: Using prefixes**

```
2.2 MΩ = 2.2 × 10⁶ Ω = 2 200 000 Ω
15 mA = 15 × 10⁻³ A = 0.015 A
P = V·I = 5 V × 15 mA = 75 mW
→ 75 mW = 0.075 W
```

**Quiz**

1. How many ohms is 47 kΩ?
   - a) 4 700
   - b) 47 000
   - c) 470 000
   - d) 0.047

   <details><summary>Answer</summary>b) 47 000. k = 10³, so 47 × 1000 = 47 000 Ω.</details>

2. Point A is +3 V relative to ground and point B is −2 V relative to ground. What is the voltage of A relative to B?
   - a) +1 V
   - b) +5 V
   - c) −5 V
   - d) −1 V

   <details><summary>Answer</summary>b) +5 V. V_AB = V_A − V_B = 3 − (−2) = 5 V.</details>

3. Conventional current flows…
   - a) in the direction electrons move
   - b) opposite to the direction electrons move
   - c) only in AC circuits
   - d) from − to + outside a battery

   <details><summary>Answer</summary>b) opposite to the direction electrons move. Conventional current is defined for positive charges, so it points opposite to electron motion.</details>

4. Why is the ground pin of a plug longer than the others?
   - a) It carries more current
   - b) It connects first and disconnects last, for safety
   - c) It is easier to manufacture
   - d) It sets the 120 V

   <details><summary>Answer</summary>b) It connects first and disconnects last, for safety. The metal case is grounded before power arrives and stays grounded until power is gone.</details>


## 3. Ohm’s law, sign conventions & resistor power

*Lecture 3 · 9/4*

A resistor turns voltage into a proportional current: V = I·R. The power it turns into heat is P = V·I = I²R = V²/R. Every resistor has a power rating, and exceeding it makes it hot, then burnt.

**Step by step**

1. Ohm’s law: V = I·R. Conductance G = 1/R (siemens, S), so I = G·V. R is in V/A = Ω.
2. I–V graph: if you plot current (y) against voltage (x), a resistor gives a straight line through the origin with slope = G = 1/R. A steeper line = smaller resistance. (Lab 1 does exactly this.)
3. Draw schematics neatly: positive voltages at the top, inputs on the left, wires only horizontal/vertical, as few crossings as possible.
4. Active sign convention (sources): the current arrow leaves the + terminal; V·I = power delivered.
5. Passive sign convention (resistors and everything else): the current arrow enters the + terminal; V·I = power absorbed. Ohm’s law V = IR is written with the passive convention.
6. Models: “All models are wrong, some are useful.” Ohm’s law is a model: it fits resistors well but not LEDs, whose I–V curve bends sharply.
7. Power in a resistor: P = V·I. Substitute Ohm’s law: P = I²R = V²/R. The resistor converts this electrical power into heat.

![A schematic: a source and a resistor drawn the standard way.](img/image150.jpg)
![Sign conventions: current into + (passive) vs out of + (active).](img/image78.jpg)
![Resistor power: P = V·I.](img/image125.jpg)
![Analogy: a spring (F = y·k) behaves like a resistor (V = I·R).](img/image86.jpg)

**Example: Current and power in a resistor**

```
R = 4.7 kΩ, V = 12 V
I = V/R = 12 / 4700 = 2.55 mA
P = V²/R = 144 / 4700 = 30.6 mW
→ Well under a ¼ W rating.
```

**Quiz**

1. An I–V plot (I on y, V on x) has slope 0.02 A/V. What is R?
   - a) 0.02 Ω
   - b) 20 Ω
   - c) 50 Ω
   - d) 500 Ω

   <details><summary>Answer</summary>c) 50 Ω. Slope = 1/R → R = 1/0.02 = 50 Ω.</details>

2. Ohm’s law V = IR uses which sign convention?
   - a) Active
   - b) Passive
   - c) Either, it doesn’t matter
   - d) Neither

   <details><summary>Answer</summary>b) Passive. Current enters the + terminal of the resistor: the passive sign convention.</details>

3. A 100 Ω resistor has 3 V across it. How much power does it dissipate?
   - a) 0.03 W
   - b) 0.09 W
   - c) 0.3 W
   - d) 300 W

   <details><summary>Answer</summary>b) 0.09 W. P = V²/R = 9/100 = 0.09 W = 90 mW.</details>

4. Which component does NOT obey Ohm’s law?
   - a) A 1 kΩ resistor
   - b) A 10 Ω power resistor
   - c) An LED
   - d) A 2 MΩ resistor

   <details><summary>Answer</summary>c) An LED. An LED’s I–V curve is not a straight line, so there is no single R.</details>


## 4. Colour code, power rating, derating & standard values

*Lecture 3–4*

How do you read a resistor, and how hard can you push it? The colour bands give the value and tolerance. The power rating sets the maximum voltage or current. Good engineers derate: they stay well below the rating.

**Step by step**

1. 4-band colour code: digit, digit, multiplier, tolerance. Black 0, brown 1, red 2, orange 3, yellow 4, green 5, blue 6, violet 7, grey 8, white 9. Gold = ±5%.
2. Example: yellow-violet-orange-gold = 4, 7, ×10³ = 47 000 Ω ± 5%. The tolerance band is spaced a little apart so you know which end to start from.
3. Maximum voltage from the rating: P = V²/R → Vmax = √(P·R). Maximum current: P = I²R → Imax = √(P/R).
4. Derating means using a part at a fraction of its rating (a safety factor), like an elevator rated for 4500 lb that really holds much more. Heat speeds up wear: temperature rises with power, and high temperature shortens a part’s life.
5. Why it matters: safety factors below 1 cause disasters (the class examples: the Titan submersible, the Citicorp building, overheating CPUs). The Code of Hammurabi (1754 BC) already made builders responsible for houses that fell down.
6. Standard values: with ±10% tolerance, a 1000 Ω part can be 900–1100 Ω. The next value should start where this one ends: 1.1·R₀ = 0.9·R₁ → R₁ = 1.222·R₀. That gives about 12 values per decade (E12: 10, 12, 15, 18, 22, 27, 33, 39, 47, 56, 68, 82). ±5% gives 24 per decade (E24).

![4-band and 5-band resistor colour code chart.](img/image26.jpg)
![Reading a colour code: brown-black-red = 10 × 10² = 1000 Ω ± 5%.](img/image172.jpg)
![Rated power depends on linearity, accuracy, ambient temperature, installation and lifetime.](img/image175.jpg)
![Standard values: Rₙ = R₀·1.21ⁿ, the 10% and 5% series.](img/image176.jpg)

**Example: Maximum voltage on a 2 W, 120 Ω resistor**

```
P = V²/R → V = √(P·R)
V = √(2 × 120) = √240
= 15.5 V
→ −15.5 V ≤ V ≤ 15.5 V
```

**Example: Derate a 3 W, 220 Ω resistor by a factor of 2**

```
P_max = 3 W / 2 = 1.5 W
P = I²R → I = √(P/R)
I = √(1.5 / 220) = 0.0826 A
→ I_max = 82.6 mA
```

**Quiz**

1. Bands: red, red, orange, gold. Value?
   - a) 223 Ω
   - b) 2.2 kΩ ±5%
   - c) 22 kΩ ±5%
   - d) 220 kΩ ±10%

   <details><summary>Answer</summary>c) 22 kΩ ±5%. 2, 2, ×10³ = 22 000 Ω; gold = ±5%.</details>

2. Maximum safe voltage across a ¼ W, 400 Ω resistor?
   - a) 10 V
   - b) 100 V
   - c) 1.6 V
   - d) 20 V

   <details><summary>Answer</summary>a) 10 V. V = √(P·R) = √(0.25 × 400) = √100 = 10 V.</details>

3. Derate a 1 W, 100 Ω resistor by 2. Maximum current?
   - a) 100 mA
   - b) 70.7 mA
   - c) 50 mA
   - d) 10 mA

   <details><summary>Answer</summary>b) 70.7 mA. P = 0.5 W; I = √(0.5/100) = 0.0707 A.</details>

4. Why are standard resistor values spaced by about 1.22× for ±10% parts?
   - a) Marketing
   - b) So the tolerance ranges of neighbouring values just touch
   - c) Because of the colour code
   - d) Because 1.22 is the square root of 1.5

   <details><summary>Answer</summary>b) So the tolerance ranges of neighbouring values just touch. 1.1·R₀ = 0.9·R₁ → R₁/R₀ = 1.222, so every resistance is covered by some part.</details>


## 5. Real sources: constant voltage / constant current

*Lecture 4*

An ideal voltage source gives any current; a real one can’t. A bench supply has two settings, a voltage limit and a current limit, and the load decides which one is in charge (CV or CC mode).

**Step by step**

1. What happens when you ask too much? A real voltage source can catch fire, fail, blow a fuse, shut down, or limit the current (the good choice). A real current source similarly limits the voltage.
2. CV/CC supply: you set Vset and Iset. It tries to hold Vset (CV mode) unless that would need more than Iset; then it holds Iset (CC mode) and lets the voltage drop.
3. How to decide: assume CV and compute I = Vset/R. If I ≤ Iset, it’s CV. Otherwise it’s CC: I = Iset and V = Iset·R.
4. Rule of thumb: a lower resistance draws more current → CC. A higher resistance draws less → CV.
5. Maximum power from the supply happens when both limits are reached together: R = Vset/Iset, P = Vset·Iset.
6. Models get more abstract: reality → quantum electrodynamics → classical electromagnetics (Maxwell) → lumped circuits → digital. Each layer is simpler and less exact; we use the simplest that works.

![Real sources: lines of constant power; the supply’s rectangle is set by its voltage and current limits.](img/image171.jpg)
![CV and CC regions of the bench supply.](img/image101.jpg)
![Models nest: quantum → electromagnetics → lumped circuit → digital.](img/image189.jpg)
![Maxwell’s equations: the classical electromagnetics layer.](img/image56.jpg)

**Example: 8 V, 2 A supply driving 3 Ω**

```
Assume CV: I = 8/3 = 2.667 A
2.667 A > 2 A limit → not CV
CC mode: I = 2 A, V = 2 × 3 = 6 V
6 V < 8 V, consistent
→ CC mode: 2 A, 6 V
```

**Quiz**

1. Supply set to 5 V, 20 mA. You connect 100 Ω. What does it do?
   - a) CV: 5 V, 50 mA
   - b) CC: 20 mA, 2 V
   - c) CC: 20 mA, 5 V
   - d) Shuts down

   <details><summary>Answer</summary>b) CC: 20 mA, 2 V. CV would need 50 mA > 20 mA, so it goes to CC: V = 0.02 × 100 = 2 V.</details>

2. Supply set to 10 V, 1 A. You connect 50 Ω. Mode?
   - a) CV mode, 0.2 A
   - b) CC mode, 1 A
   - c) CC mode, 0.2 A
   - d) CV mode, 1 A

   <details><summary>Answer</summary>a) CV mode, 0.2 A. I = 10/50 = 0.2 A < 1 A, so it stays in CV.</details>

3. Supply set to 12 V and 0.5 A. Which resistance draws the most power?
   - a) 6 Ω
   - b) 24 Ω
   - c) 48 Ω
   - d) 2.4 Ω

   <details><summary>Answer</summary>b) 24 Ω. Both limits together: R = 12/0.5 = 24 Ω, P = 6 W.</details>

4. Lowering the load resistance tends to push the supply into…
   - a) CV mode
   - b) CC mode
   - c) Neither
   - d) It depends on colour

   <details><summary>Answer</summary>b) CC mode. Lower R → more current → hits the current limit → CC.</details>


## 6. Lumped circuits & Kirchhoff’s voltage law

*Lecture 5*

KVL: around any closed loop, the voltage rises equal the voltage drops (they add to zero). It works because in the lumped-circuit model wires are ideal and voltage only depends on position, like height on a bike ride that ends where it started.

**Step by step**

1. Lumped-circuit simplifications: wires are ideal (no voltage across them), the circuit’s layout doesn’t matter, and there is no radiation. Capacitors and inductors put back the time-varying fields we threw away.
2. Dave’s bicycle law: ride up and down hills and come back home: total climb = total descent. Voltage is the same: going round a loop and returning to the start, Σrises = Σdrops.
3. How to apply KVL step by step: (1) pick a starting point and a direction; (2) walk the loop; (3) entering a component at − and leaving at + is a rise (+), entering at + and leaving at − is a drop (−); (4) set the sum to 0; (5) solve.
4. Sources in series add algebraically: a 5 V and a 4 V source stacked + to − give 9 V.
5. KVL holds for instantaneous voltages. For AC, you can’t simply add rms values (see the signals lecture).
6. Dave’s pipe law (for KCL next): water into a T-junction equals water out.

![Lumped circuit: KVL and KCL are what’s left of Maxwell’s equations when fields are confined to components.](img/image181.jpg)
![Dave’s bicycle law: altitude rises and drops around a closed path add to zero.](img/image177.jpg)
![KVL: Σ rises = Σ drops, with a 5 V and a 4 V source.](img/image19.jpg)
![Voltage sources in series act like one source of their algebraic sum.](img/image187.jpg)

**Example: Two sources in series**

```
Start at the bottom, go clockwise
Rise through 4 V source: +4
Rise through 5 V source: +5
Drop through V_out: −V_out
+4 + 5 − V_out = 0
→ V_out = 9 V
```

**Example: One source flipped**

```
Drops: −(−4) − 5 + V_out = 0
4 − 5 + V_out = 0
→ V_out = 1 V
```

**Quiz**

1. Two sources, 3 V and 6 V, are in series with the same polarity. Total?
   - a) 3 V
   - b) 9 V
   - c) 18 V
   - d) 2 V

   <details><summary>Answer</summary>b) 9 V. Same polarity → they add: 9 V.</details>

2. A 12 V source drives two resistors in series. One has 7 V across it. The other has…
   - a) 12 V
   - b) 19 V
   - c) 5 V
   - d) 7 V

   <details><summary>Answer</summary>c) 5 V. KVL: 12 = 7 + V₂ → V₂ = 5 V.</details>

3. KVL is valid for…
   - a) instantaneous voltages
   - b) rms voltages always
   - c) only DC
   - d) only resistors

   <details><summary>Answer</summary>a) instantaneous voltages. KVL holds moment by moment. Adding rms values of AC sources generally gives the wrong answer.</details>

4. In the lumped-circuit model, the voltage across an ideal wire is…
   - a) the source voltage
   - b) 0 V
   - c) half the source
   - d) depends on length

   <details><summary>Answer</summary>b) 0 V. Ideal wires have zero resistance, so zero voltage.</details>


## 7. KCL, series & parallel, voltage divider

*Lecture 6 · 9/16*

KCL: the currents into any node add to zero (what flows in flows out). With KVL and KCL you can derive the two most useful shortcuts: series resistors add and the voltage divider.

**Step by step**

1. A node is everything connected by ideal wire. Write Σ(currents in) = 0, counting currents leaving as negative.
2. Series: the same current goes through each part. Req = R₁ + R₂ + …
3. Parallel: the same voltage is across each part. Conductances add: Geq = G₁ + G₂ + …, so 1/Req = 1/R₁ + 1/R₂ + … For two: R₁R₂/(R₁+R₂).
4. Voltage divider (derived): KVL: Vin − IR₁ − IR₂ = 0 → I = Vin/(R₁+R₂). Then Vout = I·R₂ = Vin·R₂/(R₁+R₂).
5. Current divider: in parallel, the current splits so that the smaller resistor gets more current: Iin = V(1/R₁ + 1/R₂).
6. “Equivalent but not the same”: two series resistors can be replaced by one for calculating current, but the voltage in the middle disappears.

![KCL: the sum of currents into the top node is zero (2 A and 3 A sources).](img/image30.jpg)
![Series (same current) and parallel (same voltage) connections.](img/image11.jpg)
![Resistors in series: KVL derivation of R_eq = R₁ + R₂.](img/image168.jpg)
![Resistors in parallel: 1/R_eq = 1/R₁ + 1/R₂ + 1/R₃.](img/image132.jpg)

**Example: Voltage divider**

```
V_in = 6.6 V, R₁ = 29.6 kΩ (top), R₂ = 15.8 kΩ (bottom)
V_out = 6.6 × 15.8 / (29.6 + 15.8)
= 6.6 × 0.348
→ V_out = 2.297 V
```

**Example: KCL at a node**

```
3 A in, I out, −2 A in
−2 + 3 − I = 0
→ I = 1 A
```

**Quiz**

1. 10 kΩ in series with 15 kΩ, all in parallel with 22 kΩ. R_eq?
   - a) 47 kΩ
   - b) 11.7 kΩ
   - c) 25 kΩ
   - d) 6.6 kΩ

   <details><summary>Answer</summary>b) 11.7 kΩ. 25 k ‖ 22 k = 25×22/47 = 11.70 kΩ.</details>

2. A divider has R₁ = 3 kΩ (top), R₂ = 1 kΩ (bottom) and V_in = 8 V. V_out?
   - a) 6 V
   - b) 2 V
   - c) 2.67 V
   - d) 4 V

   <details><summary>Answer</summary>b) 2 V. 8 × 1/(3+1) = 2 V.</details>

3. Into a node: 5 mA, 2 mA. Out: 4 mA and I. I = ?
   - a) 11 mA
   - b) 3 mA
   - c) 1 mA
   - d) 7 mA

   <details><summary>Answer</summary>b) 3 mA. 5 + 2 = 4 + I → I = 3 mA.</details>

4. Which is true for parallel components?
   - a) Same current
   - b) Same voltage
   - c) Resistances add
   - d) Voltages add

   <details><summary>Answer</summary>b) Same voltage. Parallel parts share the same two nodes, so the same voltage.</details>


## 8. Voltmeters, ammeters, ohmmeters & the DMM

*Lecture 6–7*

An ideal meter measures without disturbing the circuit: it uses zero power. That one rule tells you everything: a voltmeter must draw no current (infinite input resistance, connect in parallel), and an ammeter must drop no voltage (zero resistance, connect in series).

**Step by step**

1. Ideal voltmeter: P = V·I = 0 with V ≠ 0 → I = 0 → Rin = ∞. Real DMMs (like the 34461A) have Rin ≈ 10 MΩ.
2. Loading: that 10 MΩ sits in parallel with whatever you measure. With kΩ resistors it doesn’t matter; with MΩ resistors it changes the reading a lot (a favourite exam trick).
3. Ranges: a meter measures 1000 V by dividing it down. For a 10 V full scale and 10 MΩ total: R₂ = 10 MΩ × 10/1000 = 100 kΩ and R₁ = 9.9 MΩ.
4. Ideal ammeter: P = 0 with I ≠ 0 → V = 0 → Rin = 0. Real ammeters have a small resistance (below 1 Ω up to ~100 Ω on low ranges).
5. Wrong connection = fire! A voltmeter replaces air (put it across). An ammeter replaces a wire (break the circuit and put it in). An ammeter across a source is a short circuit: likely meter and circuit damage.
6. Ohmmeter: pushes a known current and measures the voltage: R = V/I. Power off the circuit first. Its test leads add 2RL, so small resistances read too high → use the 4-wire method (separate current and sense leads).
7. DMM = Digital Multi-Meter: always V, I, R; usually continuity and diode test; sometimes temperature, frequency, capacitance. It does not measure energy or fields. A 6½-digit DMM is accurate to about ±0.0035%.
8. Non-contact tools: voltage pens sense the electric field (they rely on you being grounded and depend on geometry); clamp meters sense the magnetic field around a wire to infer current.

![Ideal and real voltmeter: R_in in parallel with what you measure.](img/image107.jpg)
![Voltmeter ranges: a divider scales 1000 V down.](img/image126.jpg)
![Ideal and real ammeter: P = IV with V = 0.](img/image59.jpg)
![Ammeters have very low input resistance, typically < 1 Ω to ~100 Ω.](img/image95.jpg)

**Example: DMM loading on a MΩ divider**

```
V = 2.6 V, R₁ = 20.5 MΩ, R₂ = 10.4 MΩ
Without meter: 2.6 × 10.4/30.9 = 0.875 V
DMM 10 MΩ ‖ R₂ = 10.4×10/20.4 = 5.098 MΩ
With meter: 2.6 × 5.098/(20.5 + 5.098)
→ Reads 0.518 V, not 0.875 V
```

**Quiz**

1. An ideal voltmeter has input resistance…
   - a) 0 Ω
   - b) 50 Ω
   - c) 10 MΩ
   - d) infinite

   <details><summary>Answer</summary>d) infinite. Zero power with nonzero V means zero current, so R_in → ∞. (Real DMMs: ~10 MΩ.)</details>

2. How is an ammeter connected?
   - a) In parallel with the part
   - b) In series with the part
   - c) Across the supply
   - d) Either way

   <details><summary>Answer</summary>b) In series with the part. It replaces a wire in the path of the current.</details>

3. Two 10 MΩ resistors divide 10 V. What does a 10 MΩ DMM read across the bottom one?
   - a) 5 V
   - b) 3.33 V
   - c) 10 V
   - d) 6.67 V

   <details><summary>Answer</summary>b) 3.33 V. Bottom becomes 10 M ‖ 10 M = 5 MΩ; 10 × 5/(10 + 5) = 3.33 V.</details>

4. Why use the 4-wire ohms method?
   - a) To measure AC
   - b) To remove the test-lead resistance from small readings
   - c) To measure current
   - d) It is faster

   <details><summary>Answer</summary>b) To remove the test-lead resistance from small readings. Separate sense leads measure the voltage right at the resistor, so lead resistance doesn’t add.</details>


## 9. Circuit practice & SPICE simulation

*Lecture 8 · 9/18*

Most circuits in this class reduce to one loop once you combine series and parallel parts. Do it by hand first, then check with SPICE (LTspice), the circuit simulator used in Lab 3.

**Step by step**

1. Step 1: combine parallel groups (product over sum) and series chains (add) until one loop is left.
2. Step 2: KVL around the loop: total source voltage = I × total R → find I.
3. Step 3: go back out: V across any part = I × its (combined) R. Watch polarity: if the current enters the − end, the voltage is negative.
4. SPICE = Simulation Program with Integrated Circuit Emphasis. Workflow: draw the schematic (GUI) → netlist → solver with a model library → plot.
5. Analyses: .op (bias point: every node voltage and branch current), .dc (sweep a source: x-axis = input voltage/current), .ac (sweep frequency: x-axis = frequency), .tran (x-axis = time).
6. SPICE gotchas: it is case-insensitive, so 1M is 1 milli! Write 1Meg for mega.
7. Not series or parallel? (a bridge) → use nodal or mesh analysis, or simulate.
8. Making connections: twist-and-pray, wire nuts, bolting, crimping, clamps… and soldering (Lab 3) for a permanent, low-resistance joint.

![Circuit #1: 5 V and 4 V sources, 3.9 kΩ, 1512 Ω, 810 Ω, 1.8 kΩ.](img/image34.jpg)
![…reduces to 9 V across 8022 Ω.](img/image114.jpg)
![Circuit #2: the 1512 Ω is really 5.6 kΩ ‖ 2.1 kΩ.](img/image188.jpg)
![Circuit #3: 8 V and 6 V sources with a 12 kΩ, 1753 Ω and more.](img/image64.jpg)

**Example: Circuit #1**

```
Sources add: 5 V + 4 V = 9 V
R_total = 3900 + 1512 + 810 + 1800 = 8022 Ω
I = 9 / 8022 = 1.122 mA
V_out = I × 1512 Ω
→ V_out = 1.696 V
```

**Example: Circuit #4**

```
(10 k + 15 k) ‖ 22 k = 25×22/47 = 11 702 Ω
R_total = 11 702 + 5100 + 3000 + 1000 = 20 802 Ω
I = 5 V / 20 802 Ω = 240 µA
V_out = 240 µA × 5100 Ω = 1.226 V; V_C = 240 µA × 11 702 Ω = 2.813 V
→ V_out = 1.226 V
```

**Quiz**

1. Which SPICE analysis puts frequency on the x-axis?
   - a) .op
   - b) .dc
   - c) .ac
   - d) .tran

   <details><summary>Answer</summary>c) .ac. .ac sweeps frequency.</details>

2. In SPICE, the value 1M means…
   - a) 1 mega
   - b) 1 milli
   - c) 1 micro
   - d) an error

   <details><summary>Answer</summary>b) 1 milli. SPICE is case-insensitive; M = milli. Use 1Meg for 10⁶.</details>

3. A 12 V source drives 2 kΩ in series with (6 kΩ ‖ 3 kΩ). Current?
   - a) 3 mA
   - b) 1.09 mA
   - c) 6 mA
   - d) 1.33 mA

   <details><summary>Answer</summary>a) 3 mA. 6‖3 = 2 kΩ; total 4 kΩ; I = 12/4 k = 3 mA.</details>

4. Same circuit: voltage across the 6 kΩ ‖ 3 kΩ pair?
   - a) 6 V
   - b) 4 V
   - c) 8 V
   - d) 3 V

   <details><summary>Answer</summary>a) 6 V. 3 mA × 2 kΩ = 6 V.</details>


## 10. Signals: DC, periodic waves & RMS

*Lecture 9*

Signals carry power or information. To compare a wave with DC you use its RMS value: the DC voltage that would heat a resistor the same amount. Sine: Vrms = Vp/√2. Rectangle from 0: Vrms = √D·Vp.

**Step by step**

1. Three kinds of signal: DC (power, biasing), periodic (power, timing, test), complex (data, audio, video: carries information).
2. DC originally meant current in one direction; today it means a voltage that doesn’t change significantly over the time you care about. A battery is DC even though it slowly runs down.
3. Period and frequency: T = time for one cycle; f = 1/T (Hz).
4. Peak and peak-to-peak: Vp is measured from zero, Vpp from bottom to top. If the wave is centred on 0, Vpp = 2Vp; otherwise not.
5. Wave shapes: triangle (continuous, piecewise linear), ramp/sawtooth (discontinuous, used in scanning), rectangle (clocks and digital). Square wave = rectangle with TH = TL. Duty cycle D = TH/T.
6. RMS from power: P = V²/R, so average power over a cycle gives Vrms = √(average of V²). Rectangle with low = 0: √D·Vp. General rectangle: √(D·VH² + (1−D)·VL²). DC: Vrms = V. Sine: Vp/√2.
7. Sine waves: y(t) = A·sin(ωt + φ), A = Vpeak, φ = phase (rad or °), ω = 2πf rad/s (one cycle = 2π rad). Sines come from rotating machines, solve differential equations easily, and can build any other wave.
8. War of the currents: DC power needs a power plant every few blocks; AC with transformers can step voltage up for long lines, which is why the grid is AC (120 V rms, 60 Hz in North America).

![Signals: DC (power, biasing), periodic (power, timing, test), complex (information).](img/image137.jpg)
![Original meaning of DC: current flows in one direction.](img/image110.jpg)
![Triangle wave: continuous, piecewise linear.](img/image66.jpg)
![V_p vs V_pp.](img/image54.jpg)

**Example: Wall outlet**

```
120 V rms, 60 Hz sine
V_p = √2 × 120 = 169.7 V → lowest value −169.7 V
ω = 2π × 60
→ ω = 377 rad/s
```

**Example: Rectangle: 0 to 5 V, D = 25%**

```
V_rms = √D × V_p
= √0.25 × 5
→ 2.5 V rms
```

**Quiz**

1. A sine has 10 V peak. RMS?
   - a) 10 V
   - b) 7.07 V
   - c) 14.1 V
   - d) 5 V

   <details><summary>Answer</summary>b) 7.07 V. 10/√2 = 7.07 V.</details>

2. Period 2 ms. Frequency?
   - a) 2 kHz
   - b) 500 Hz
   - c) 0.5 Hz
   - d) 50 Hz

   <details><summary>Answer</summary>b) 500 Hz. f = 1/T = 1/0.002 = 500 Hz.</details>

3. A 0-to-4 V rectangular wave is high 1/4 of the time. RMS?
   - a) 1 V
   - b) 2 V
   - c) 4 V
   - d) 2.83 V

   <details><summary>Answer</summary>b) 2 V. √0.25 × 4 = 2 V.</details>

4. Angular frequency of a 1 kHz sine?
   - a) 1000 rad/s
   - b) 6283 rad/s
   - c) 159 rad/s
   - d) 3142 rad/s

   <details><summary>Answer</summary>b) 6283 rad/s. ω = 2πf = 6283 rad/s.</details>


## 11. Oscilloscope, probe grounding, triggering & the function generator

*Lecture 10*

The oscilloscope is a voltmeter that draws a graph of V against time. Its ground clip is connected to earth, so it must go on circuit ground. Triggering makes a repeating wave stand still. The function generator assumes a 50 Ω load, so into a high-impedance circuit it gives twice the voltage you set.

**Step by step**

1. Block diagram: range (attenuator/amplifier) → analog-to-digital converter → memory → display / computer interface, one chain per channel.
2. Probe grounding: every probe’s ground clip is tied to earth through the scope’s power cord. Clip it to the circuit’s ground. Clipping it to some other node shorts that node to ground through the scope: too much current, and the probe lead can melt.
3. Display: vertical = volts/div, horizontal = time/div. Count divisions × scale.
4. Triggering: the scope captures many sweeps. Each sweep starts when the signal crosses the trigger level on the chosen slope, so the same point of the wave always lands at the same place and the trace looks stable.
5. Function generator model: a source Vs in series with 50 Ω. It sets Vs to twice the voltage you dial, assuming a 50 Ω load so half drops inside.
6. Into a big load (e.g. 1 kΩ or more), almost no voltage drops inside, so you see nearly 2× the set amplitude.
7. DMM block diagram: range → ADC → display/memory. More resolution = slower readings.

![Oscilloscope block diagram: range → ADC → memory → display.](img/image156.jpg)
![Probe grounding: clip ground to the bottom (ground) node only.](img/image146.jpg)
![Scope display: 2 V/div and 1 V/div traces.](img/image161.jpg)
![Acquisition: many sweeps overlaid line up at the trigger point.](img/image193.jpg)

**Example: Generator into 1 kΩ**

```
Set 1 Vpp → internal V_s = 2 Vpp
I = 2 / (50 + 1000) = 1.905 mA pp
V_out = I × 1000
→ V_out = 1.905 Vpp (almost 2×)
```

**Quiz**

1. You set the generator to 2 Vpp and connect a 10 kΩ load. Roughly what do you measure?
   - a) 1 Vpp
   - b) 2 Vpp
   - c) 4 Vpp
   - d) 0 Vpp

   <details><summary>Answer</summary>c) 4 Vpp. V_s = 4 Vpp internally; almost all of it appears across 10 kΩ.</details>

2. Where must the scope probe’s ground clip go?
   - a) Any node
   - b) The circuit’s ground
   - c) The positive supply
   - d) Nowhere

   <details><summary>Answer</summary>b) The circuit’s ground. It is connected to earth; anywhere else creates a short through the scope.</details>

3. What does the trigger level do?
   - a) Sets volts/div
   - b) Picks the point where each sweep starts, so the trace is stable
   - c) Changes the frequency
   - d) Turns on the probe

   <details><summary>Answer</summary>b) Picks the point where each sweep starts, so the trace is stable. Every sweep starts at the same voltage and slope.</details>

4. A wave spans 4 divisions at 0.5 ms/div per cycle. Frequency?
   - a) 2 kHz
   - b) 500 Hz
   - c) 250 Hz
   - d) 4 kHz

   <details><summary>Answer</summary>b) 500 Hz. T = 2 ms → f = 500 Hz.</details>


## 12. Capacitors

*Lecture 11*

A capacitor is two conductors separated by an insulator. Charge piles up on the plates: q = C·v. Current through it depends on how fast the voltage changes: i = C·dv/dt. So it blocks DC, passes fast changes, and stores energy.

**Step by step**

1. What happens: an electron goes into one plate and another comes out of the other plate, so current flows in the wires, but no electron crosses the insulator.
2. Displacement current: the atoms in the insulator (dielectric) stretch: positive parts pulled one way, negative the other. That movement of charge counts as current, and stores energy. With it, KCL still holds.
3. q = Cv: more charge needs more energy per charge, i.e. more voltage. C = q/v in coulombs per volt = farads. Typical values from ~1 pF to several F (supercaps).
4. Parallel plates: C = εA/d (bigger plates, thinner insulator, higher permittivity → more C). Even a sheet of plastic wrap between foil makes ~300 nF.
5. Terminal equation (passive sign convention): i = C·dv/dt, and v(t) = (1/C)∫i dt. For DC after a long time dv/dt = 0 → i = 0: a capacitor is an open circuit at DC.
6. For a sine v = sin(ωt): i = Cω·cos(ωt), so the current grows with frequency: a capacitor “passes” high frequencies. This makes it a frequency selector (filters, Lab 5).
7. Mechanical analog: a rubber membrane in a pipe. Water can’t pass through, but pushes back as it stretches.
8. Symbols: two flat lines (non-polarised); one curved/+ marked (polarised, electrolytic). Unintended capacitances aren’t drawn but always exist.
9. R, L, C together: V = iR, V = L·di/dt, V = (1/C)∫i dt. These integro-differential equations model a huge part of physics.

![A capacitor in a circuit with LEDs: plates and insulator.](img/image105.jpg)
![AC circuit: an LED pair lights through a capacitor.](img/image52.jpg)
![Capacitor current: charge in on one plate, out of the other.](img/image121.jpg)
![Displacement current: dielectric atoms stretch.](img/image32.jpg)

**Example: Charge on a capacitor**

```
C = 10 µF, V = 5 V
q = C·V = 10×10⁻⁶ × 5
→ q = 50 µC
```

**Example: Current from a ramp**

```
C = 1 µF, voltage rises 2 V in 1 ms
dv/dt = 2000 V/s
i = C·dv/dt = 1×10⁻⁶ × 2000
→ i = 2 mA
```

**Quiz**

1. A capacitor in a DC circuit, after a long time, behaves like…
   - a) a short circuit
   - b) an open circuit
   - c) a resistor
   - d) a battery that keeps charging

   <details><summary>Answer</summary>b) an open circuit. dv/dt = 0 → i = 0.</details>

2. Doubling the plate area of a parallel-plate capacitor…
   - a) halves C
   - b) doubles C
   - c) doesn’t change C
   - d) quadruples C

   <details><summary>Answer</summary>b) doubles C. C = εA/d is proportional to A.</details>

3. Units of capacitance?
   - a) Henry
   - b) Farad = coulomb/volt
   - c) Ohm
   - d) Siemens

   <details><summary>Answer</summary>b) Farad = coulomb/volt. C = q/v → C/V = F.</details>

4. As frequency increases, the current through a capacitor (same voltage amplitude)…
   - a) decreases
   - b) stays the same
   - c) increases
   - d) becomes zero

   <details><summary>Answer</summary>c) increases. i = Cω cos(ωt): amplitude ∝ ω.</details>


## 13. Op amps: VCVS, inverting, non-inverting, transimpedance

*Lecture 12*

An op amp is a voltage-controlled voltage source with a huge gain (µ ≈ 100 000). With negative feedback the inputs end up at the same voltage, and the gain depends only on the resistors: inverting −RF/RIN, non-inverting 1 + R₁/R₂.

**Step by step**

1. VCVS: Vout = µ·Vin. Example: µ = 5, 2 V in → 10 V out.
2. An op amp is a VCVS with µ → ∞, measuring the difference V₊ − V₋. Real limits: the output can’t go beyond the supply rails, so it clips.
3. Linear operation: with µ = 100 000 and a 10 V output, the input difference is only 0.1 mV ≈ 0. So in the linear region: V₊ = V₋, and no current flows into the inputs.
4. Inverting amplifier: V₊ = 0, so V₋ = 0 (virtual ground). KCL at V₋: Vin/RIN + Vout/RF = 0 → Vout/Vin = −RF/RIN. Needs a negative supply to output negative voltages.
5. Non-inverting amplifier: V₋ = Vout·R₂/(R₁+R₂) = Vin → Vout/Vin = 1 + R₁/R₂. With R₁ = 0 it’s a voltage follower (gain 1, no input power but real output power).
6. Wire it right: feedback must go to the − input. Swap + and − and it’s unstable (it slams to a rail).
7. Transimpedance amplifier: converts a current into a voltage. On your board: a 0.07 Ω sense resistor and a non-inverting gain of 1 + 150k/4.75k = 32.58 → 2.281 V per A (used in Labs 6 and 11). A capacitor in the feedback reduces gain at high frequency (filters noise).
8. 741 pin-out: 2 = inverting input, 3 = non-inverting input, 4 = −V, 7 = +V, 6 = output, 1/5 = offset null.

![Voltage-controlled voltage source with gain µ = 5.](img/image106.jpg)
![An op amp is a VCVS where µ → ∞.](img/image71.jpg)
![Real-world limitations: the output can’t exceed the supply.](img/image131.jpg)
![Linear operation: V_out = µV_in with µ = 100 000.](img/image60.jpg)

**Example: Inverting amplifier**

```
R_IN = 10 kΩ, R_F = 50 kΩ, V_in = 0.5 V
Gain = −50/10 = −5
V_out = −5 × 0.5
→ V_out = −2.5 V
```

**Example: Non-inverting amplifier**

```
R₁ = 50 kΩ (feedback), R₂ = 10 kΩ, V_in = 0.1 V
Gain = 1 + 50/10 = 6
→ V_out = 0.6 V
```

**Example: Board current sensor**

```
Gain = 1 + 150k/4.75k = 32.58
Z = 0.07 Ω × 32.58 = 2.281 Ω
I = 1.5 A → V = 1.5 × 2.281
→ V = 3.42 V
```

**Quiz**

1. Inverting amp: R_IN = 2 kΩ, R_F = 20 kΩ, V_in = 0.3 V. V_out?
   - a) 3 V
   - b) −3 V
   - c) 3.3 V
   - d) −0.3 V

   <details><summary>Answer</summary>b) −3 V. Gain −10 → −3 V.</details>

2. Non-inverting amp with R₁ = 30 kΩ (feedback) and R₂ = 10 kΩ. Gain?
   - a) 3
   - b) 4
   - c) −3
   - d) 0.25

   <details><summary>Answer</summary>b) 4. 1 + 30/10 = 4.</details>

3. A transimpedance amplifier has Z = 2.281 Ω. Input 0.8 A. Output?
   - a) 0.35 V
   - b) 1.82 V
   - c) 2.28 V
   - d) 0.8 V

   <details><summary>Answer</summary>b) 1.82 V. V = Z·I = 2.281 × 0.8 = 1.825 V.</details>

4. With negative feedback in the linear region…
   - a) V₊ ≫ V₋
   - b) V₊ = V₋ and no input current
   - c) the output is always 0
   - d) the gain is µ

   <details><summary>Answer</summary>b) V₊ = V₋ and no input current. The huge gain forces the input difference to ~0.</details>


## 14. Analog vs digital & number systems

*Lecture 13*

Analog signals are voltages proportional to something real. Digital signals use a few discrete levels, usually two (binary). Computers count in binary, and we write long binary numbers in hexadecimal (one hex digit = 4 bits).

**Step by step**

1. Analog: voltage is an analog of a physical quantity (sound, light, temperature). Information depends on accuracy and bandwidth. Today we usually do: analog input → digital processing → analog output.
2. Digital: the voltage is quantised into a few levels. Two levels (binary) is easiest because transistors only need to be fully ON or fully OFF, which wastes the least power.
3. Place value: in decimal each place is ×10. In binary each place is ×2: 128 64 32 16 8 4 2 1.
4. Binary → decimal: add the place values where there is a 1. 01110010 = 64 + 32 + 16 + 2 = 114.
5. Decimal → binary: divide by 2 repeatedly and read the remainders bottom-up. 23 → 11 r1 → 5 r1 → 2 r1 → 1 r0 → 0 r1 → 10111.
6. Counting: with N bits you can count 0 to 2ᴺ − 1 (4 bits: 0–15, 8 bits: 0–255).
7. Hexadecimal: digits 0–9, A=10 … F=15; place values 1, 16, 256, 4096, 65536. Each hex digit is exactly 4 bits, so group binary in fours from the right.
8. Conventions: 13228d = 13 228 (decimal), 0x33AC or 33ACh (hex), 0b0011001110101100 (binary).

![Analog signal: voltage is an analog of a physical quantity.](img/image167.jpg)
![Digital voltage: quantised into discrete steps.](img/image83.jpg)
![Binary signal: two levels (high/true/1, low/false/0).](img/image3.jpg)
![Decimal 23 → binary 10111 by repeated division.](img/image190.jpg)

**Example: Hex ↔ binary**

```
0x2D38 → 2=0010, D=1101, 3=0011, 8=1000
= 0b0010110100111000
0b100011011100100 → group: 100 0110 1110 0100
= 0x46E4
→ Group by 4 bits
```

**Quiz**

1. 0b00101101 in decimal?
   - a) 45
   - b) 37
   - c) 90
   - d) 29

   <details><summary>Answer</summary>a) 45. 32 + 8 + 4 + 1 = 45.</details>

2. Decimal 200 in hex?
   - a) 0xC8
   - b) 0xD0
   - c) 0x8C
   - d) 0xC0

   <details><summary>Answer</summary>a) 0xC8. 200 = 12×16 + 8 → C8.</details>

3. 0x3F in binary?
   - a) 0b00111111
   - b) 0b00110101
   - c) 0b11110011
   - d) 0b00011111

   <details><summary>Answer</summary>a) 0b00111111. 3 = 0011, F = 1111.</details>

4. Largest number in 10 bits?
   - a) 1000
   - b) 1023
   - c) 1024
   - d) 511

   <details><summary>Answer</summary>b) 1023. 2¹⁰ − 1 = 1023 (that’s why the ADC tops out at 1023).</details>


## 15. Microcontrollers, the ALU & assembly language

*Lecture 13–14*

A microcontroller is a whole small computer on one chip: CPU, memory (flash + RAM) and peripherals (I/O pins, timers, ADC…). Its ALU does simple operations on registers, one clock tick at a time. You program it in assembly (Lab 7) or C (Labs 8–12).

**Step by step**

1. Microcontroller vs microprocessor: integrated memory, lower cost, lower power, smaller, no cooling, few extra parts, and built-in peripherals: I/O pins, oscillator, ADC, voltage references, PWM, debug interface, timer/counter, watchdog timer, serial interfaces.
2. Watchdog timer: resets the chip automatically if the program stops responding.
3. ATmega4809: 8-bit AVR, 48 kB flash, 32 general-purpose registers r0–r31, ports A–F (pins PA0…PF6). We run it at 20 MHz (3.33 MHz in Lab 7 with the default prescaler).
4. ALU (arithmetic logic unit) operations: add, subtract, compare, AND, OR, XOR, complement, increment, decrement, move, shift, rotate.
5. 8-bit maths and the carry: 99 + 160 = 259, which doesn’t fit in 8 bits: the result is 00000011 (3) and the carry flag is set. 99 − 99 = 0 sets the zero flag.
6. Discrete time: everything happens on clock ticks. Most AVR instructions take one cycle; branches and some others take 2–3.
7. Machine language vs assembly: ADD r11, r7 is the 16-bit code 0000 1100 1011 0111 (format 000011rdddddrrrr). Assembly is the human-readable version; the assembler translates it.
8. Programming flow: assembly (or C) → assembler/compiler → machine code (hex) → programmer → flash memory on the chip.
9. Key instructions: ldi (load immediate), mov, add, sub, subi, inc, dec, clr, cpi (compare immediate), breq/brne (branch if equal/not equal), brcc/brcs (carry clear/set), rjmp (jump), out (write an I/O register).

![Microcontroller architecture: microprocessor + memory + I/O on one chip.](img/image88.jpg)
![Architecture: microprocessor, non-volatile memory, memory, I/O.](img/image148.jpg)
![AVR architecture block diagram: flash, registers, ALU, peripherals.](img/image117.jpg)
![ATmega4809 pin-out on the project board.](img/image138.jpg)

**Example: Buzzer in assembly**

```
ldi r16, 0b01000000 ; bit 6
out PORTF_DIR, r16 ; PF6 = output
loop: ldi r16, 0b01000000
out PORTF_OUT, r16 ; PF6 high
ldi r16, 0b00000000
out PORTF_OUT, r16 ; PF6 low
rjmp loop
→ PF6 toggles forever → square wave on the buzzer
```

**Example: Machine code for ADD r11, r7**

```
Format 000011 r ddddd rrrr
d = 11 = 01011, r = 7 = 00111
r’s top bit = 0, rrrr = 0111
→ 0000 1100 1011 0111
```

**Quiz**

1. What does `cpi r16, 11` followed by `breq done` do?
   - a) Adds 11 to r16
   - b) Jumps to done if r16 equals 11
   - c) Loads 11 into r16
   - d) Always jumps

   <details><summary>Answer</summary>b) Jumps to done if r16 equals 11. cpi compares; breq branches if the result was zero (equal).</details>

2. 8-bit addition 200 + 100. What is in the register?
   - a) 300
   - b) 44, with carry set
   - c) 255
   - d) 0

   <details><summary>Answer</summary>b) 44, with carry set. 300 − 256 = 44; the carry flag records the overflow.</details>

3. Which is stored in the flash memory of your microcontroller?
   - a) The program
   - b) Register values
   - c) The ADC reading
   - d) The display brightness

   <details><summary>Answer</summary>a) The program. Flash is non-volatile program memory.</details>

4. Assembly language is…
   - a) the same as C
   - b) a human-readable form of the machine instructions
   - c) only for PCs
   - d) interpreted at run time

   <details><summary>Answer</summary>b) a human-readable form of the machine instructions. Each line maps to one machine instruction.</details>


## 16. Ports & C, Morse, LED drivers, ESD & electrical safety

*Lecture 15 (Lesson 13)*

Each port (A…F) has registers: DIR (1 = output), OUT (what an output drives) and IN (what the pin reads). C lets you write PORTA_OUT = 0b11110111; instead of assembly. This lecture also covers C data types and how to stay safe with electricity.

**Step by step**

1. Port registers: PORTA_DIR, PORTA_OUT and PORTA_IN together control pins PA0…PA7, one bit per pin.
2. A byte = 8 bits = 0…255 (0x00…0xFF). Bigger numbers use more bytes; negative numbers use the top bit as a sign; text uses ASCII/Unicode; decimals use IEEE floating point.
3. The same byte means different things: 0xA6 as unsigned char = 166, as signed char = −90, as a character = ‘¦’. The C type decides.
4. C types (AVR): unsigned char 0…255; signed char −128…127; unsigned int 0…65 535; signed int −32 768…32 767; long = 4 bytes.
5. C rules: a program is a set of functions; exactly one is named main; functions take 0+ typed arguments and return 0 or 1 typed value; statements end with ;; comments start with //. int main(void): returns int, takes nothing.
6. Morse code: dot = 1 unit on, dash = 3 on, gap inside a letter = 1, between letters = 3, between words = 7. SOS = ··· −−− ···.
7. LED drivers: a pin can source current (LED to ground, 1 = on) or sink it (LED from +5 V, 0 = on). Our board sinks: the LEDs are active-low. A totem-pole output uses a p-FET to pull up and an n-FET to pull down; n-channel FETs are better in silicon, so sinking is stronger.
8. ESD: static from your body (thousands of volts) can destroy chips. Use a wrist strap/ground mat and touch ground first.
9. Shock and burns: about 290 US electrocutions per year (≈45 from consumer products). Skin resistance can be > 100 kΩ dry but much less wet; ~10 mA makes you unable to let go, ~100 mA across the heart can be fatal. Burns come from high voltage, high current, RF and hot parts (soldering!).
10. Grounding protects people: a metal case connected to earth sends fault current to ground instead of through you. GFCI compares current out and back; a difference means current is leaking (maybe through a person) and it trips. Breakers: overcurrent (wiring), ground-fault (shock), arc-fault (fire).

![PORTA_OUT bits drive pins PA0–PA7.](img/image75.jpg)
![PORTA_DIR switches each pin between input and output.](img/image43.jpg)
![A port pin: OUT, DIR and IN registers.](img/image73.jpg)
![C data types: the byte A6 as unsigned (166), signed (−90) or a character.](img/image42.jpg)

**Example: Which LED is lit?**

```
PORTA_DIR = 0b11111111 (all outputs)
PORTA_OUT = 0b11110111 → only PA3 is 0
LEDs are active-low → the LED on PA3 is on
PORTC_OUT bit 0 = 0 turns on Q5 (LED enable)
→ The LED on PA3 (D4) lights
```

**Quiz**

1. PORTA_DIR = 0b00001111. Which pins are outputs?
   - a) PA4–PA7
   - b) PA0–PA3
   - c) All
   - d) None

   <details><summary>Answer</summary>b) PA0–PA3. Bits 0–3 are 1 → PA0–PA3 are outputs.</details>

2. The byte 0xFF as a signed char is…
   - a) 255
   - b) −1
   - c) −127
   - d) 0

   <details><summary>Answer</summary>b) −1. Two’s complement: 0xFF = −1.</details>

3. In Morse code, the gap between letters is…
   - a) 1 unit
   - b) 3 units
   - c) 7 units
   - d) 5 units

   <details><summary>Answer</summary>b) 3 units. 1 inside a letter, 3 between letters, 7 between words.</details>

4. A GFCI trips when…
   - a) the current is too high
   - b) the current going out and coming back differ
   - c) the voltage is low
   - d) a lamp is unplugged

   <details><summary>Answer</summary>b) the current going out and coming back differ. A difference means current is leaking to ground, possibly through a person.</details>


## 17. Switches, bit masks, if statements & the multiplexed display

*Lecture 16*

Buttons pull a pin to ground, so pressed = 0. To test one button you AND the port with a mask that has a 1 only at that bit. The 4-digit display lights one digit at a time, fast enough that your eye sees all four. Integer / and % split a number into digits.

**Step by step**

1. Switch to logic: a switch and a pull-up resistor make a 0/1 signal. A pull-up holds the pin at 1; pressing connects it to ground (0). Problems: incompatible or unsafe logic levels, the ‘in-between’ position of a slide switch, and switch bounce (one press looks like several).
2. Bitwise AND: each bit separately: 1 only if both are 1. PORTE_IN & 0b00000001 keeps only bit 0 (UP) and clears the rest.
3. If with buttons: if ((PORTE_IN & 0b00000001) == 0) { /* UP pressed */ }. UP = bit 0, OK = bit 1, DOWN = bit 2.
4. Bitwise vs logical: x = 0b01010101, y = 0b10101010. x & y = 0 (no common 1 bits) but x && y = 1 (both are non-zero = true). Use & for masks, && to combine conditions.
5. Other operators: ! (logical NOT), ~ (flip every bit), z++ (add 1), parentheses force the order: always bracket (PORTE_IN & mask).
6. Why multiplex the display? 4 digits × 8 segments + more = 34 LEDs but only 27 pins. So the digits share segment lines and a transistor turns on one digit at a time, for ~1.5 ms each.
7. Segments are active-low too: 0 = lit.
8. Integer division: in C, / on ints throws away the fraction: 42/10 = 4. % gives the remainder: 42 % 10 = 2. (On floats, / gives 4.2.)
9. Loops: for (i = 1; i <= 10; i++) runs 10 times: initialise once, test before each pass, update after each pass.

![Switch for logic: an SPDT switch between +5 V and ground.](img/image97.jpg)
![A push button with a pull-up resistor to +5 V.](img/image10.jpg)
![An if statement checking the UP button with a mask.](img/image103.jpg)
![The problem: 34 LEDs, only 27 pins.](img/image50.jpg)

**Example: Which button?**

```
PORTE_IN = 0b01101101
Mask OK = 0b00000010
AND → 0b00000000 = 0
→ OK (bit 1) is pressed
```

**Example: Split 6837 into digits**

```
6837 / 1000 = 6
6837 % 1000 / 100 = 8
6837 % 100 / 10 = 3
6837 % 10 = 7
→ 6, 8, 3, 7
```

**Quiz**

1. 0x71 & 0x0F = ?
   - a) 0x70
   - b) 1
   - c) 0x7F
   - d) 113

   <details><summary>Answer</summary>b) 1. 0111 0001 AND 0000 1111 = 0000 0001 = 1.</details>

2. Which test is TRUE when DOWN (bit 2) is pressed?
   - a) (PORTE_IN & 0b00000100) == 0
   - b) (PORTE_IN & 0b00000100) == 1
   - c) PORTE_IN == 4
   - d) (PORTE_IN | 4) == 0

   <details><summary>Answer</summary>a) (PORTE_IN & 0b00000100) == 0. Pressed = 0, so the masked bit is 0.</details>

3. In C with ints: 57 / 10 and 57 % 10?
   - a) 5.7 and 0
   - b) 5 and 7
   - c) 6 and 3
   - d) 5 and 0

   <details><summary>Answer</summary>b) 5 and 7. Integer division truncates: 5 remainder 7.</details>

4. x = 0b00001111, y = 0b11110000. x && y = ?
   - a) 0
   - b) 1
   - c) 0b11111111
   - d) 0b00000000

   <details><summary>Answer</summary>b) 1. Both are non-zero (true), so logical AND = 1, even though x & y = 0.</details>


## 18. Timing: oscillators, the real-time counter & seconds display

*Lecture 17*

Every clock is an oscillator plus a counter. Our board uses a 32 768 Hz quartz tuning fork and the chip’s real-time counter (RTC): it counts crystal ticks in RTC_CNT and sets an overflow flag each time CNT passes the period register PER.

**Step by step**

1. Oscillator: something with two states and fast transitions, like a pendulum or paddle. A quartz tuning fork bends when you apply an electric field and then rings at a precise frequency: 32 768 Hz = 2¹⁵.
2. Counter: RTC_CNT is a 16-bit counter (0–65 535). It counts prescaled crystal ticks.
3. Period and overflow: when CNT reaches PER it goes back to 0 and sets the overflow bit in RTC_INTFLAGS. Your code waits for that bit and clears it by writing a 1.
4. Accurate stopwatch: PER = 327 with no prescaling → one overflow every 328/32 768 s ≈ 10.0 ms. The loop shows the display (~7.5 ms), then waits for the overflow, then adds one hundredth. The crystal, not the code, sets the pace.
5. Seconds: prescale ÷32 768 → 1 tick per second; PER = 59 → overflow every minute. RTC_CNT is then the seconds (0–59 = 0b0–0b111011).
6. Show seconds on 6 LEDs: the LEDs are active-low, so invert: PORTA_OUT = ~RTC_CNT;. Keep the top bits for the colon LEDs: PORTA_OUT = 0b00111111 & ~RTC_CNT;.
7. while loops run 0 or more times (test first).

![Clock states: two states with fast transitions.](img/image92.jpg)
![Real-time counter: 32 768 Hz crystal → prescaler → CNT, compared with PER → overflow.](img/image93.jpg)
![Stopwatch timing: the display takes ~7.5 ms per pass.](img/image79.jpg)
![Stopwatch with the RTC: display, wait for overflow, reset flag, increment.](img/image145.jpg)

**Example: Overflow period**

```
Prescale ÷1, PER = 327
States 0…327 = 328 ticks
T = 328 / 32 768 s
→ 10.0098 ms
```

**Example: Seconds on LEDs**

```
RTC_CNT = 2 = 0b000010
~RTC_CNT = 0b11111101
Only bit 1 is 0 → one LED lit
→ PORTA_OUT = 0b11111101
```

**Quiz**

1. Prescale ÷32 768 and PER = 59. How often does the RTC overflow?
   - a) Every second
   - b) Every minute
   - c) Every hour
   - d) Every 59 ms

   <details><summary>Answer</summary>b) Every minute. 1 tick/s, 60 states → 60 s.</details>

2. Why invert RTC_CNT before writing it to PORTA_OUT?
   - a) The LEDs are active-low
   - b) To count down
   - c) To make it faster
   - d) It’s required by C

   <details><summary>Answer</summary>a) The LEDs are active-low. A 1 bit should light an LED, which needs a 0 on the pin.</details>

3. An alien RTC: crystal 32 768 Hz, prescale ÷1024, PER = 99. Overflow period?
   - a) 3.125 s
   - b) 3.2 s
   - c) 1 s
   - d) 100 s

   <details><summary>Answer</summary>a) 3.125 s. 1024/32 768 = 31.25 ms per tick; 100 ticks = 3.125 s.</details>

4. How do you clear the RTC overflow flag?
   - a) Write 0 to it
   - b) Write 1 to it
   - c) Read RTC_CNT
   - d) It clears itself

   <details><summary>Answer</summary>b) Write 1 to it. This flag is ‘write 1 to clear’: RTC_INTFLAGS = 0b00000001.</details>


## 19. The ADC, functions & measuring energy

*Lecture 18*

The analog-to-digital converter turns 0 to Vref into a number 0–1023 (10 bits): V = Vref·code/1023. Averaging many readings beats noise. Wrapping the measurement in a C function lets you call it anywhere. Energy is the sum of V·I·Δt.

**Step by step**

1. ADC transfer curve: a staircase. 0 V → 0, Vref → 1023 (0b1111111111). Step size = Vref/1023 (4.2 mV with 4.3 V).
2. Internal reference: the chip makes 1.1 V from a bandgap and scales it (0.55 … 4.3 V). We use 4.3 V; it must be above the voltage you measure, so AVDD (5 V) goes through a divider first.
3. ADC block: a multiplexer picks the input (ADC0_MUXPOS), you start a conversion (ADC0_COMMAND = 1) and wait until it clears, then read ADC0_RES.
4. Resolution by averaging: one reading can only be 5.006 or 5.010; averaging 8 (or 64) readings gives values in between and less noise.
5. Division by powers of 2 is a shift: 4288/16 = 268, which is just the binary number shifted right 4 places. (The class notes show 28, a typo.)
6. Fractions: 1/8 = 0b0.001 is exact in binary; 1/10 is not, so floats have tiny rounding errors.
7. Functions: float measure_AVDD(void) { …; return AVDD; } then AV = measure_AVDD();. The return type comes first; void = no arguments.
8. Energy: power = V·I; energy = ∫V·I dt ≈ Σ V·I·Δt. The camera-charging plot shows high power at first, then tapering.

![ADC: V_in = V_ref·ADC/1023.](img/image70.jpg)
![The staircase: each step is one code.](img/image109.jpg)
![Internal reference: bandgap → 1.1 V → scaled to 4.3 V.](img/image82.jpg)
![ADC block diagram: multiplexer, ADC, result.](img/image130.jpg)

**Example: ADC code**

```
V_in = 2.446 V, V_ref = 4.3 V
code = 2.446/4.3 × 1023 = 581.9
→ 582
```

**Example: Energy in one loop**

```
AVDD = 5.065 V, I = 1.076 A → P = 5.450 W
Δt = 0.666 s
E = 5.450 × 0.666
→ 3.63 J
```

**Quiz**

1. 10-bit ADC, V_ref = 4.3 V, result 300. V_in?
   - a) 1.261 V
   - b) 1.290 V
   - c) 3.00 V
   - d) 0.300 V

   <details><summary>Answer</summary>a) 1.261 V. 4.3 × 300/1023 = 1.261 V.</details>

2. What does ADC0_MUXPOS do?
   - a) Sets the reference
   - b) Selects which pin the ADC measures
   - c) Starts a conversion
   - d) Stores the result

   <details><summary>Answer</summary>b) Selects which pin the ADC measures. It is the multiplexer’s input selector.</details>

3. 2 W for 30 minutes. Energy?
   - a) 60 J
   - b) 3600 J
   - c) 1 J
   - d) 120 J

   <details><summary>Answer</summary>b) 3600 J. 2 × 1800 = 3600 J.</details>

4. Why must AVDD (5 V) go through a divider before the ADC?
   - a) The ADC is too slow
   - b) 5 V is above the 4.3 V reference
   - c) To save power
   - d) To invert it

   <details><summary>Answer</summary>b) 5 V is above the 4.3 V reference. Anything above V_ref reads 1023.</details>


## 20. USB, USB-C charging, do/while, XOR & the complete code

*Lecture 19–20*

USB grew from data cables to power delivery. A USB-C port must not apply power until it knows a device is attached: it reads the CC lines. The final project uses a do/while loop to wait, XOR to toggle a pin, and combines Labs 10–12 into one program.

**Step by step**

1. History: Centronics printers sent 8 bits at once over 25 wires; serial cables had 9 wires but used ~3 (and not always the same 3). USB standardised data and power.
2. USB-C is reversible and symmetric, so a port doesn’t know if it’s a charger or a device, or which way the cable is plugged. A 48 V USB-PD supply plugged into something that expects 5 V (like the ESE 123 clock) can burn it.
3. CC detection: the charger pulls CC1/CC2 up (our board: 22 kΩ → advertises 1.5 A). A device pulls one down with 5.1 kΩ (Rd) → ~0.94 V. An active cable puts 1 kΩ (Ra) on the other line → ~0.2 V. Open = 5 V. Power is enabled only when a CC line reads in the Rd window.
4. Older dedicated chargers signalled by shorting D+ to D− (< 200 Ω).
5. Connector sequence: exclude objects → connect shield/ground → power → data (that’s why some pins are longer).
6. Battery life depends on charge cycles, temperature, state of charge, time at full charge and deep discharges. Worst: hot and full. Chargers lose energy as heat at every conversion stage (~90% each).
7. do/while: do { statements } while (condition); runs at least once, then repeats while the condition is true. In C, false = 0, true = anything else.
8. XOR toggles bits: 0b11000101 ^ 0b00001000 = 0b11001101. PORTE_OUT ^= 0b00001000; flips PE3 each time.
9. Complete code combines: USB power and energy (Lab 11), USB-C power control (Lab 12), accurate clock and time setting (Lab 10), plus an alarm, self-test, better charge termination, more seconds display modes, a self-correcting crystal, and tolerance to short power cuts (the supercap).

![USB charger specification: D+ shorted to D− = dedicated charging port.](img/image90.jpg)
![USB-C charging: Rp pull-ups on the charger, Rd pull-down in the device.](img/image139.jpg)
![USB-C pin list and mating sequence.](img/image123.jpg)
![USB-C receptacle pin-out (it’s symmetric).](img/image74.jpg)

**Example: CC voltage with a device**

```
Pull-up 22 kΩ to 5 V, device 5.1 kΩ to ground
V = 5 × 5.1/(22 + 5.1)
→ 0.94 V → device present
```

**Example: XOR toggle**

```
PORTE_OUT = 0b11000101
^ 0b00001000
= 0b11001101 (bit 3 flipped)
→ Do it again → back to 0b11000101
```

**Quiz**

1. CC1 = 0.95 V, CC2 = 5.0 V. What’s connected?
   - a) Nothing
   - b) A cable only
   - c) A device (with a passive cable)
   - d) An active cable only

   <details><summary>Answer</summary>c) A device (with a passive cable). 0.95 V = Rd (device); 5 V = open.</details>

2. A do/while loop runs its body…
   - a) zero or more times
   - b) at least once
   - c) exactly once
   - d) never if the condition is false

   <details><summary>Answer</summary>b) at least once. The test is at the end.</details>

3. 0b10100000 ^ 0b11110000 = ?
   - a) 0b01010000
   - b) 0b10100000
   - c) 0b11110000
   - d) 0b00000000

   <details><summary>Answer</summary>a) 0b01010000. XOR: 1 where the bits differ.</details>

4. Why can USB-C be dangerous for simple devices?
   - a) It is always 5 V
   - b) A PD charger can supply up to 48 V and it’s symmetric, so roles are unclear
   - c) Its cables are too thin
   - d) It has no ground

   <details><summary>Answer</summary>b) A PD charger can supply up to 48 V and it’s symmetric, so roles are unclear. Power must not be applied until the roles and voltage are negotiated.</details>


## 21. Extra: electric fields in gases & plasma

*Last lecture*

When the electric field is strong enough, a gas stops being an insulator. Fields pull nuclei and electrons apart; collisions knock more electrons free, and the gas becomes a plasma: an ionised, conducting gas.

**Step by step**

1. Electric field and voltage: E = ΔV/d. The field is the slope of the “voltage roof”, and V = ∫E·ds.
2. Gas atoms have a positive nucleus and negative electrons. In a field, the nucleus is pulled toward the negative side and electrons toward the positive side.
3. Avalanche: fast electrons collide with atoms and knock out more electrons, releasing a lot of energy (light and heat).
4. Plasma applications: neon and fluorescent lights, plasma etching for chips, arcs in switches (a problem the arc-fault breaker detects).

![Gas atoms between charged plates.](img/image141.jpg)
![Switch opening: the electric field across the gap E = ΔV/d.](img/image118.jpg)

**Quiz**

1. 12 V across a 0.1 mm gap. Electric field?
   - a) 1.2 kV/m
   - b) 120 kV/m
   - c) 120 V/m
   - d) 1.2 V/m

   <details><summary>Answer</summary>b) 120 kV/m. E = 12/0.0001 = 120 000 V/m.</details>

2. A plasma is…
   - a) a very cold gas
   - b) an ionised, conducting gas
   - c) a type of capacitor
   - d) a liquid metal

   <details><summary>Answer</summary>b) an ionised, conducting gas. Free electrons and ions make it conduct.</details>
