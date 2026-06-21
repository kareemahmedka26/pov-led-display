# Quick Start Guide

## Prerequisites

- **Hardware:**
  - ATmega328P microcontroller
  - 16 MHz external crystal with 20 pF load caps
  - A3144 hall-effect sensor
  - 8× 5mm LEDs (any color)
  - 8× 220Ω resistors
  - 10µF and 0.1µF bypass capacitors
  - 5V regulated power supply
  - AVR programmer (USBASP, USBtiny, or Arduino as ISP)

- **Software:**
  - `avr-gcc` (AVR C compiler)
  - `avr-libc` (C standard library for AVR)
  - `avrdude` (programmer interface)
  - `make` (build tool)

### Install Tools (macOS example)
```bash
brew install avr-gcc avrdude
```

### Install Tools (Linux example)
```bash
sudo apt-get install gcc-avr avr-libc avrdude make
```

## Build & Flash in 3 Steps

### 1. Build the firmware
```bash
cd pov-led-display
make build
```

Produces `pov-display.hex` (ready to flash).

### 2. Program the fuses (ONE TIME ONLY)
Connect your AVR programmer to the MCU and run:
```bash
make fuse
```

This configures the MCU to use the external 16 MHz crystal instead of the internal oscillator.

**Fuse values set:**
- **lfuse = 0xFF** → External crystal, 16 MHz, no clock division
- **hfuse = 0xDE** → BOD disabled
- **efuse = 0x05** → Default (no change)

### 3. Flash the firmware
```bash
make flash
```

The hex file is written to the MCU's flash memory. The display should be ready immediately (or when powered with a rotating magnet).

## Verify Installation

After flashing:
1. Connect 5V power to the MCU
2. Spin the arm by hand (or with a motor) past the hall sensor
3. Observe the LEDs light in sync with rotation
4. Text "KAREEM" should appear in the air

## Change the Message

Edit `src/main.c`, line 19:
```c
#define MESSAGE "KAREEM"
```

Change to any text, e.g.:
```c
#define MESSAGE "HELLO"
```

Then rebuild and reflash:
```bash
make clean
make build
make flash
```

## Wiring Checklist

- [ ] Crystal (16 MHz) on XTAL1/XTAL2 with 20 pF load caps
- [ ] Hall sensor output to PD2 (INT0) via clean rising edge
- [ ] 8 LEDs on PORTB (PB0–PB7) with 220Ω series resistors
- [ ] All LEDs share common cathode to GND
- [ ] 5V and GND to MCU
- [ ] 10µF bulk cap + 0.1µF bypass caps near VCC pins
- [ ] AVR programmer connected to ICSP header for initial setup

## Troubleshooting

### avrdude: "Device signature = 0x000000"
- No power to MCU
- Programming header not connected properly
- Check connections: MISO, MOSI, SCK, VCC, GND, RST

### avrdude: "Device signature != expected"
- Wrong part selected (check Makefile: `MCU = atmega328p`)
- Programmer not detected (check USB connection)
- Try power cycling the board

### MCU boots to wrong speed or no crystal
- Fuse bits not programmed correctly
- Run `make fuse` again
- Verify: `avrdude -p atmega328p -c usbasp -U lfuse:r:-:h`

### No rotation detection (LEDs don't light)
- Hall sensor not triggering (check magnet position, 3–5 mm gap)
- INT0 interrupt not enabled (firmware issue; recompile and reflash)
- Rotation is too slow (need at least ~100 RPM to be visible)

### Text appears unstable or jumbled
- Rotation speed too high (ISRs can't keep up; adjust `NUM_COLUMNS` in `include/timer.h`)
- Hall sensor is noisy (add 100 nF bypass cap near output pin)
- Timer1 clock source incorrect (verify fuses with `avrdude`)

## File Structure

```
pov-led-display/
├── src/                          # Firmware source
│   ├── main.c                    # Entry point & initialization
│   ├── timer.c                   # Rotation sensing & column timing
│   ├── display.c                 # Framebuffer & LED output
│   └── font.c                    # 5x7 bitmap font data
├── include/                      # Header files
│   ├── timer.h
│   ├── display.h
│   └── font.h
├── docs/                         # Documentation
│   ├── HARDWARE.md              # Pin mapping & schematics
│   ├── BOM.md                   # Bill of materials
│   ├── DATASHEETS.md            # Component datasheets & links
│   ├── schematic.svg            # Electrical schematic
│   └── datasheets/              # PDF datasheets (optional)
├── Makefile                      # Build system (avr-gcc + avrdude)
├── platformio.ini                # Alternative PlatformIO config
├── README.md                     # Full documentation & design guide
├── LICENSE                       # MIT license
├── .gitignore                    # Git ignore rules
└── QUICKSTART.md                 # This file
```

## Design Overview (30 seconds)

- **Sensor:** Hall-effect switch detects magnet once per revolution → INT0 interrupt
- **Measurement:** ISR captures Timer1 count → calculates rotation period
- **Timing:** Timer1 CTC mode fires every (period / 120) ticks → outputs 1 framebuffer column per interrupt
- **Adaptation:** Period measurement is low-pass filtered; Timer1 compare value is updated each revolution → display stays locked to RPM even as speed varies
- **Result:** 8-pixel-tall text painted in the air as the arm spins

## Next Steps

1. **Breadboard prototype:** Build on a breadboard with jumper wires (no soldering required)
2. **Test with hand:** Spin by hand past the sensor at 200–500 RPM
3. **Add a motor:** Use a small 3V–6V DC motor (3000–6000 RPM) for continuous operation
4. **Enhancements:**
   - Add UART debug output (RPM, column count)
   - Serial message updates (wireless or UART)
   - Multiple display modes (scrolling, animation)
   - Brightness control via PWM

## Support & References

- **ATmega328P Datasheet:** http://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-7810-8-bit-AVR-Microcontroller-ATmega328P_Datasheet.pdf
- **A3144 Hall Sensor:** http://www.allegromicro.com/en/Products/Part-Numbers/3144/
- **AVR-GCC Manual:** https://gcc.gnu.org/onlinedocs/gcc/AVR-Options.html
- **AVRfreaks Forum:** https://www.avrfreaks.net/

