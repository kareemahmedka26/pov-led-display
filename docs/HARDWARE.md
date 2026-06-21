# Hardware Documentation

Detailed pin mappings, electrical schematics, and mechanical setup for the POV LED display.

## Pin Mapping: ATmega328P

### Port B (PORTB) – LED Output

| Pin Name | Pin # | Function           | Direction | Notes                              |
|:---------|:------|:-------------------|:----------|:-----------------------------------|
| PB0      | 12    | LED 0 (bottom)     | Output    | 220Ω series resistor to LED anode |
| PB1      | 13    | LED 1              | Output    | 220Ω series resistor              |
| PB2      | 14    | LED 2              | Output    | 220Ω series resistor              |
| PB3      | 15    | LED 3 (center)     | Output    | 220Ω series resistor              |
| PB4      | 16    | LED 4              | Output    | 220Ω series resistor              |
| PB5      | 17    | LED 5              | Output    | 220Ω series resistor              |
| PB6      | 18    | LED 6              | Output    | 220Ω series resistor              |
| PB7      | 19    | LED 7 (top)        | Output    | 220Ω series resistor              |

**Electrical:** Each LED is active-HIGH (GPIO pulls to VCC via resistor). All LEDs share a common cathode to GND.

### Port D (PORTD) – Interrupt & Crystal

| Pin Name | Pin # | Function           | Direction | Notes                             |
|:---------|:------|:-------------------|:----------|:----------------------------------|
| PD0      | 2     | RXD (unused)       | N/A       | Can be used for UART in future    |
| PD1      | 3     | TXD (unused)       | N/A       | Can be used for UART in future    |
| PD2      | 4     | INT0 (hall sensor) | Input     | Rising edge trigger, no pull-up   |
| PD3–6    | 5–8   | (unused)           | N/A       |                                   |
| PD7      | 9     | (unused)           | N/A       |                                   |

### Port C (PORTC) – Crystal Pins

| Pin Name | Pin # | Function           | Direction | Notes                 |
|:---------|:------|:-------------------|:----------|:----------------------|
| PC6/RESET| 1     | RESET              | Input     | Pull to GND via 10µF  |
| XTAL1    | 9     | Crystal input      | Input     | 16 MHz crystal        |
| XTAL2    | 10    | Crystal output     | Output    | 16 MHz crystal        |

**Decoupling:** 0.1µF caps on VCC near pins 7, 20 (power pins). 20pF load caps on crystal (XTAL1/2 to GND).

## Functional Diagram

```
                    ┌─────────────────────────────────┐
                    │    ATmega328P @ 16 MHz          │
                    │                                 │
        ┌──────────►│PD2 (INT0)                       │
        │           │                                 │
    Hall │           │                                 │
    Effect│          │                                 │
    Sensor│          │ Timer1 CTC                      │
        │           │                                 │
        └──┬────────┤                                 │
           │        │      ISR drives PORTB           │
         100nF      │                                 │
           │        │                                 │
          GND       │ PB0–PB7 (LED outputs)          │
                    │ ┌──────┬──────┬───┬──────────┐  │
                    │ │ LED0 │ LED1 │...│  LED7    │  │
                    │ └──┬───┴──┬───┴───┴───┬───────┘  │
                    │    │ 220Ω  │ 220Ω  ... │ 220Ω   │
                    │    │       │           │        │
                    │    └───┬───┴───────────┴────────┘
                    │        │
                    │       GND
                    │
     XTAL1/XTAL2 ───┤ (Crystal)
     16 MHz          │ 20pF–GND on each pin
                    │
     VCC ────┬──────┤ (5V stable power)
             │      │
            10µF    0.1µF (decoupling)
             │      │
            GND    GND

```

## Electrical Schematic (ASCII)

```
Rotating Arm:                      Fixed Chassis:
─────────────                      ─────────────

  [Magnet]                         [Hall Sensor A3144]
      ↓ (passes magnet)                  ↓ (detects, pulses)
   [8 LEDs]                        [PD2 INT0] ← clean edge
   │││││││                              │
   └┴┴┴┴┴┴┴                             │
   (parallel,                           │
    to PORTB)                      [MCU: ATmega328P]
                                   16 MHz crystal
                                   │
                                   ├→ PORTB (LED outputs)
                                   │
                                   ├→ Interrupt control
                                   │
                                   └→ Timer1 CTC

  [Slip Ring / Brush Ring]
   (5V power to arm)
```

## LED Circuit Detail

Each LED uses a series resistor (220Ω) to limit current:

```
PORTB pin ─────[220Ω]─────⊕────────┐
                           │ LED    │
                          GND      GND
                           │        │
                           └────────┴─ Common cathode to GND
```

**Calculations:**
- LED forward voltage: ~2V (red) or ~2.2V (green)
- Desired LED current: ~10–20 mA
- PORTB output: 5V (HIGH) or 0V (LOW)
- Resistor: (5V - 2V) / 0.020A ≈ 150Ω → use 220Ω (standard value, safe)

## Hall Sensor Wiring (A3144)

```
    +5V ────────────────────────────┐
    │                               │
    │                              LED (optional indicator)
    │                               │
    │                              ┌┴┐
    │                              │ │ 10kΩ pull-up (integrated)
    │                              └┬┘
    │                               │
   VCC ──┐                          ├─ Output to PD2 (INT0)
    │    │                          │
   10µF  ├─ A3144 (8-pin package)   │
    │    │                          │
   GND ──┴─ GND                      │
         │                          │
         └──────────────────────────┴─ GND

```

**Notes:**
- A3144 has internal pull-up (~10k) on output; no external pull-up needed on PD2
- Hall sensor triggers on rising edge (magnet approaching/passing)
- Debouncing: Firmware can filter jitter via INT0 ISR timing checks

## Crystal Oscillator

Standard ATmega328P with 16 MHz external crystal:

```
         ┌─────────────────────────────────┐
         │     16 MHz Quartz Crystal       │
         │  (HC-49/S or similar)           │
         │                                 │
    ┌────┴────┐                   ┌────────┴────┐
    │          │                   │             │
    │ XTAL1 ───┼─ PD4 (MCU pin 6)  │             │
    │ XTAL2 ───┼─ PD5 (MCU pin 7)  │             │
    │          │                   │             │
    └──┬───────┘                   └─────┬───────┘
       │  20pF                          20pF
       │   │                             │
      GND GND                           GND
```

**Load capacitance:** 16 MHz crystal typically requires 20 pF load caps. Check the specific crystal datasheet and adjust if needed (common range: 15–25 pF).

## Power Distribution

```
External 5V Supply
       │
       ├─ 10µF electrolytic (bulk, across VCC–GND near MCU)
       │
       ├─ 0.1µF ceramic (decoupling, near each power pin)
       │
       ├─ 5V to slip ring (for rotating arm LEDs + any on-arm logic)
       │
       └─ Slip ring return to GND
```

**Considerations:**
- Spinning arm with 8 LEDs at ~20 mA each = ~160 mA peak current
- Total system power (MCU + LEDs): ~200–300 mA
- Use a regulated 5V supply (e.g., LM7805 if starting from higher voltage, or a USB 5V supply)
- Add bulk capacitance near the MCU (10µF) to absorb transients
- Slip ring or brush-ring contact should be clean and low-resistance (<1Ω)

## Mechanical Assembly Suggestions

### Minimal POV Rig
1. **Bearing:** Small skateboard bearing, thrust bearing, or 3D-printed journal bearing
2. **Arm:** Lightweight carbon fiber rod, 3D-printed arm, or stiff wire (balance is critical)
3. **Magnet:** ½" × ¼" neodymium (N52 or stronger) hot-glued to arm or motor shaft
4. **Hall sensor:** Mounted on fixed support, 3–5 mm gap from magnet axis of rotation
5. **Power slip ring:** Commercial slip ring (2–10 ring sets available) or hand-made brush contacts
6. **Motor:** Optional brushed DC motor (3000–6000 RPM) for easy testing

### Quick Test Setup (no motor)
1. Hold the arm and spin by hand while observing LED output
2. Slowly increase speed while verifying text stability
3. Ideal hand-spin speed: 300–600 RPM (5–10 rev/sec)

## Firmware Configuration for Hardware

The firmware hard-codes these constants:

| Constant | Value | Meaning                                    |
|:---------|:------|:-------------------------------------------|
| `NUM_COLUMNS` | 120 | Angular slices per revolution (3° each) |
| `COL_WIDTH` | 5 | Pixels per character (matches font)     |
| `FB_WIDTH` | 600 | Total framebuffer size in pixels        |

To adjust angular resolution or timing, modify `include/timer.h` and recompile.

Example: To use 240 columns per revolution:
```c
#define NUM_COLUMNS 240  /* 1.5° per column, smoother but more interrupt load */
```

## Debugging and Validation

### Visual Inspection
1. LEDs light correctly when individual bits are set
2. No flickering or ghosting (sign of timing issues)
3. Text remains readable across a range of RPMs (300–1000 RPM typical)

### Electrical Measurements
- **VCC:** Steady 5V with less than 100 mV ripple
- **Crystal frequency:** 16 MHz ±10 ppm (use frequency counter on XTAL1)
- **Hall sensor pulse:** Clean 0–5V transitions, ~50% duty cycle

### Software Debugging (with UART enhancement)
See README.md "Future Enhancements" for UART debug output ideas (RPM, column count, ISR timing).

## Safety Notes

- **High-speed rotation:** Keep hands and loose items away during testing
- **Power:** Always ensure 5V supply is stable; large transients can corrupt SRAM
- **Crystal loading:** Mismatched load caps can cause frequency drift
- **Hall sensor placement:** Magnet should not pinch or strike the sensor; maintain 3–10 mm clearance
