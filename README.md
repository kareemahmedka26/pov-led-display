# POV LED Display

A Persistence-of-Vision (POV) LED display on an ATmega328P microcontroller. A spinning arm with 8 LEDs is synchronized to a rotating reference point, painting text in the air as it spins.

## Overview

**How POV works:** The human eye integrates light over ~10–30 ms. As the LED column spins in a circle, if we light the correct pixels at the correct angular positions, the eye sees a complete image painted in the air.

**This design:**
- **Rotation sensing:** Hall-effect switch (A3144) triggers once per revolution on external interrupt INT0
- **Column timing:** Timer1 in CTC mode outputs one 8-pixel column every ~3° of rotation (120 columns per revolution)
- **Auto-adaptive:** Measures actual rotation period each revolution and adjusts column timing, so the display stays stable even as RPM varies
- **Message:** Configurable 5x7 bitmap font, default message "KAREEM"

## Timing & Design Math

### System Clock
- **MCU:** ATmega328P @ 16 MHz (external crystal)
- **Timer1:** Clocked at F_CPU (no prescaler)

### Rotation Measurement (INT0 ISR)
Every revolution, the hall-effect magnet triggers INT0 (rising edge on PD2).

```
INT0 ISR pseudo-code:
  1. Read TCNT1 (Timer1 counter) → now_ticks
  2. Measure: rotation_period_ticks = now_ticks (since last ISR)
  3. Low-pass filter: period ← (7/8)×period + (1/8)×measured
  4. Calculate column period: col_period = period / NUM_COLUMNS
  5. Update OCR1A ← col_period
  6. Reset counters: TCNT1 ← 0, current_column ← 0
```

**Example (300 RPM):**
```
Rotation frequency: 300 RPM = 5 rev/sec = 200 ms/rev
Timer1 ticks per revolution: 200 ms × 16 MHz = 3,200,000 ticks
Columns per revolution: 120
Ticks per column: 3,200,000 / 120 = 26,667 ticks
Time per column: 26,667 ticks / 16 MHz ≈ 1.67 ms ≈ 3° arc
```

### Column Output (Timer1 CTC ISR)
Timer1 runs continuously. When TCNT1 == OCR1A, an interrupt fires:

```
Timer1 CTC ISR pseudo-code:
  1. Read framebuffer[current_column] → pixel_byte
  2. Write PORTB ← pixel_byte (output to LEDs)
  3. Increment current_column
  4. If current_column >= NUM_COLUMNS, wrap to 0
```

This fires 120 times per revolution, once every ~1.67 ms (at 300 RPM).

### Synchronization Logic
```
                Revolution Timeline (top view, 300 RPM)

  Magnet passes, INT0 fires
  ↓
  ┌─────────────────────────────────────────┐
  │ 0° ─── 3° ─── 6° ─── ... ─── 357°       │
  │ Col0   Col1   Col2        Col119         │
  │ ↑      ↑      ↑             ↑            │
  │ CTC#0  CTC#1  CTC#2        CTC#119       │
  └─────────────────────────────────────────┘

  Each CTC fires at a calculated interval.
  As RPM changes, the interval auto-adapts.
```

## Hardware Setup

### Wiring (see docs/HARDWARE.md for detailed schematic)

| Component      | Pin(s)      | Notes                                    |
|:---------------|:------------|:-----------------------------------------|
| ATmega328P     | N/A         | 28-pin DIP, external 16 MHz crystal      |
| External Crystal | XTAL1/2    | 16 MHz, 2× 20 pF load caps               |
| Hall Sensor    | PD2 (INT0)  | A3144 output to INT0, rising edge        |
| LED Column     | PB0–PB7     | 8 LEDs (red/green), 220Ω current-limit   |
| Power          | VCC/GND     | 5V, stable supply (spinning arm takes ~2W)|

### Mechanical Setup

1. **Arm:** Lightweight arm (plastic, 3D-printed, or wire) mounted on bearing
2. **Magnet:** Neodymium magnet fixed to the arm or motor shaft
3. **Hall sensor:** Fixed to the chassis, aimed at the passing magnet
4. **LED column:** 8 LEDs mounted vertically on the arm, wired to PORTB
5. **Power:** Slip ring or brush-ring for stable 5V to the rotating arm

**Critical:** The magnet must pass the hall sensor exactly once per revolution, with a clean, consistent pulse width.

## Building & Flashing

### Prerequisites
- `avr-gcc`, `avr-libc`, `avrdude` (e.g., `brew install avr-gcc avrdude` on macOS)
- AVR programmer (USBASP, USBtiny, or Arduino as ISP)
- ATmega328P with 16 MHz crystal on a dev board or bare chip on a breadboard

### Build
```bash
make build
```
Produces `pov-display.hex` (firmware binary).

### Program Fuses (ONE TIME ONLY)
The ATmega328P ships with internal 8 MHz RC oscillator. You must program the fuses to use the external crystal:

```bash
make fuse
```

**Fuse values:**
- **lfuse = 0xFF:** External crystal, 16 MHz, no clock division
- **hfuse = 0xDE:** BOD disabled (safe for development; can enable later if desired)
- **efuse = 0x05:** Default (no changes needed)

**Verify fuses after programming:**
```bash
avrdude -p atmega328p -c usbasp -U lfuse:r:-:h -U hfuse:r:-:h -U efuse:r:-:h
```

### Flash Firmware
```bash
make flash
```

Attach your programmer, power the board, and run this command. The hex file is written to the flash memory.

### Troubleshooting
- **"Device signature = 0x000000":** No power or programming lines not connected
- **"Device signature != expected":** Check MCU part number, or programmer support
- **Fuse restore (UNBRICK):** If you set wrong fuses and the crystal fails to start:
  - Use high-voltage parallel programming (HV-PPP) or
  - Use a 9.21 MHz internal clock bootloader trick (advanced)
  - Consider a standalone HV programmer device

## Changing the Message

Edit `src/main.c`, line:
```c
#define MESSAGE "KAREEM"
```

Change to any string, e.g., `"HELLO"`, `"POV"`, etc. Then:
```bash
make clean
make build
make flash
```

Note: The framebuffer is 600 pixels wide. Strings longer than ~120 characters will wrap or exceed the buffer; adjust `FB_WIDTH` in `include/display.h` if needed.

## Code Organization

```
pov-led-display/
├── src/
│   ├── main.c          # Main init and loop
│   ├── timer.c         # Rotation sensing, column timing ISRs
│   ├── display.c       # Framebuffer and LED output
│   └── font.c          # 5x7 bitmap font and rendering
├── include/
│   ├── timer.h         # Timer module interface
│   ├── display.h       # Display module interface
│   └── font.h          # Font module interface
├── docs/
│   ├── HARDWARE.md     # Detailed pin mapping and wiring
│   ├── BOM.md          # Bill of materials with part numbers
│   ├── DATASHEETS.md   # Component datasheets and links
│   └── schematic/      # Wiring diagram (SVG)
├── README.md           # This file
├── Makefile            # Build system
└── LICENSE             # MIT license
```

## Design Decisions

### Why INT0 + Timer1 CTC?

1. **Simplicity:** No complex state machine; ISRs handle all timing
2. **Accuracy:** Timer1 is hardware-timed; no jitter from software loops
3. **Adaptability:** Measured period is fed back to update column timing, so the display auto-syncs even as RPM varies
4. **Minimal overhead:** Two ISRs + main loop with minimal CPU usage

### Why No UART/Debug?

To keep the design minimal and focused on core functionality. A debug variant could add UART logging of RPM, column counts, etc.

### Why 120 Columns?

- 360° / 120 = 3° per column (fine angular resolution)
- 120 = 8 × 15, giving good divisibility for various frame rates
- At 300 RPM, CTC fires every ~1.67 ms, manageable by the ISR

Adjust `NUM_COLUMNS` in `include/timer.h` if desired; trade off angular resolution vs. column rate.

### Why IIR Filter on Period?

The measured rotation period has mechanical jitter (bearing friction, magnet position tolerance). A simple IIR (exponential moving average) smooths this without adding latency:

```
period ← (7/8) × period + (1/8) × measured
```

This gives a ~1-second time constant at typical RPM.

### Why 5x7 Font?

- Readable at POV speeds (72 dpi equivalent)
- Fits in 5 columns (matching our 8-LED column width with 1-pixel gaps)
- Standard for small displays; widely available reference designs

## Testing

1. **Without hardware:** Code compiles cleanly; verify with `avr-gcc -c src/*.c -I./include`
2. **Simulation:** A simulator like SimulAVR can run the binary, though timing won't be cycle-accurate
3. **Hardware:** Connect hall sensor, set up a test rotation, observe LED pattern

## Future Enhancements

- UART debug output (RPM, column position, performance metrics)
- Dynamic message updates (serial protocol)
- Multiple messages with auto-scroll
- Brightness control via PWM on PORTB
- Sensor calibration routine

## License

MIT License. See LICENSE file.

## References

- Atmel ATmega328P Datasheet: http://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-7810-8-bit-AVR-Microcontroller-ATmega328P_Datasheet.pdf
- A3144 Hall Effect Sensor: http://www.allegromicro.com/en/Products/Part-Numbers/3144/
- POV Display Concepts: https://en.wikipedia.org/wiki/Persistence_of_vision
