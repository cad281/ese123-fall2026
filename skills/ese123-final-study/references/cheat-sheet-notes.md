# ESE 123 cheat-sheet notes (typed from the handwritten cheat sheet)

Full scanned sheet: https://github.com/cad281/ese123-fall2026/blob/main/notes/ESE123_Cheat_Sheet.pdf

## Lab 1 – DC power & Ohm's law
- Passive sign convention: current flows **into** +. Active: current flows **out of** +.
- Derating: ¼ W resistor with factor 2 → use as ⅛ W. P = IV = I²R, I_lim = ±√(Pmax/R).
- Keysight E36312A: CH1 0–6 V, 0–5 A; CH2/CH3 0–25 V, 0–1 A.
- LED: long leg (+), short leg (−). Ammeter resistance ≈ ½ Ω.

## Lab 2 – DMM
- V and R use the same input jacks, I does not. DMM voltage input R ≈ 10 MΩ (loading!).

## Lab 3 – LTspice
- Ground = node 0. Netlist line: `R1 N001 Vout 1k` (name, node, node, value).
- k = kilo, m = milli, MEG = mega. `.op` = DC operating point; `.dc V1 0 10 0.1` = sweep (start stop step).

## Lab 4 – Function generator & scope
- `.tran 3ms` transient. Plot power: `V(n001)*I(R1)`.
- Keysight 33210A: 10 MHz, 50 Ω output impedance → open-circuit Vs = 2 × displayed Vpp (High-Z vs 50 Ω setting).
- Scope: 1 MΩ input, 10× probe → 10 MΩ. Hollow triangle = zero-time ref, solid = trigger.
- Vrms = √(mean V²). Rectangular: √(VH²·D + VL²·(1−D)); with VL = 0 → VH√D, D = tH/T. Sine: Vrms = Vp/√2, Vpp = 2Vp.

## Lab 5 – Capacitors
- τ = RC. T ≫ τ: capacitor fully charges; T ≪ τ: barely charges.
- RC low-pass (output across C) / high-pass (output across R). `.ac dec 10 1 100meg`. dB expresses voltage ratio.
- Scope Measure: AC-RMS-N cycles; cursors when auto-measure fails ("no edges", "clipped", "low signal").

## Lab 6 – Op amps
- Ideal: ΔV = 0 in linear mode, input current = 0. ΔV ≠ 0 → saturates (comparator).
- Inverting: Vo/Vin = −Rf/Rin. Non-inverting: Vo/Vin = 1 + R1/R2. Keep 1 k < R < 10 M.
- Transimpedance: Z = Vout/Iin (Ω). Half-power point: V = Vo/√2.

## Lab 7 – AVR assembly (ATmega4809)
- 32 eight-bit registers; ALU sets flags (zero, overflow). Program in flash, 16-bit program counter.
- `ldi` load immediate, `dec`, `brne` branch if zero flag NOT set (2 cycles if taken, 1 if not), `rjmp`, `out VPORTD_OUT, r20`, `nop`.

## Lab 8 – C, ports & Morse
- `#include` / `#define` preprocessor; `_delay_ms()`.
- Port pins: LEDs active-low (pin = 0 → LED on). PORTC drives Q5 transistors.
- Morse: dot = 1 unit, dash = 3, gap inside letter 1, between letters 3, between words 7.

## Lab 9 – C math
- Integer `/` truncates (15/3 = 5, 16/3 = 5, 17/3 = 5); `%` is remainder (0, 1, 2).
- `&` bitwise AND vs `&&` logical AND; `==` comparison vs `=` assignment. Buttons PE0/PE1/PE2.

## Lab 10 – RTC
- 32.768 kHz crystal; 2¹⁵ = 32768 → divide by 2 fifteen times = 1 Hz. Prescaler; CNT = number of seconds.
- for (int i = 1; i < 4; i++) runs 3 times.
