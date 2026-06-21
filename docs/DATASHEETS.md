# Component Datasheets

Official datasheets and reference documents for all components used in the POV LED display.

## Microcontroller

| Component | Manufacturer | Datasheet | Notes |
|:----------|:-------------|:----------|:------|
| ATmega328P 8-bit Microcontroller | Microchip (formerly Atmel) | [ATmega328P Datasheet (PDF)](http://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-7810-8-bit-AVR-Microcontroller-ATmega328P_Datasheet.pdf) | 28-pin DIP; 16 MHz max; used in Arduino Uno |

**Key sections for this project:**
- Pin configuration (Section 1)
- I/O Ports (Section 14.2: PORTB, PORTD)
- External Interrupts (Section 7: INT0 on PD2)
- Timer/Counter1 (Section 15: 16-bit CTC mode)
- Electrical characteristics (Section 28: VCC, GND, power supply)

## Sensors

| Component | Manufacturer | Datasheet | Notes |
|:----------|:-------------|:----------|:------|
| A3144 Hall Effect Sensor | Allegro MicroSystems | [A3144 Datasheet (PDF)](http://www.allegromicro.com/~/media/Files/Datasheets/A3144-Datasheet.ashx) | 8-pin SOP; analog/digital hybrid; ratiometric output; ~40 mV/mT sensitivity |

**Key sections:**
- Pin configuration (Figure 1)
- Electrical characteristics (Table 1: sensitivity, output voltage vs. field)
- Typical application circuits (Figure 5)
- Sensitivity and hysteresis (can tune via external comparator or use direct logic input)

## Passive Components

### Crystal Oscillator

| Component | Typical Manufacturer | Notes |
|:----------|:-------------|:----------|:------|
| 16 MHz Quartz Crystal (HC-49/S) | Abracon, Fox Electronics, Aker | Resonant frequency: 16.0000 MHz ±10 ppm; Load capacitance: 20 pF; Serial resistance ≤80 Ω |

**Recommended reference:** [Abracon ABM3 16MHz Datasheet](https://abracon.com/Resonators/ABM3.pdf)

**Key sections:**
- Frequency and tolerance
- Load capacitance (critical for accurate timing)
- Maximum drive level
- ESR (equivalent series resistance)

### Capacitors

| Capacitor Type | Value | Typical Manufacturer | Purpose |
|:----------|:------|:----------|:---------|
| Ceramic, X7R | 0.1 µF | Murata, KEMET, TDK | Decoupling (VCC bypass); place one near each power pin |
| Ceramic, NP0/C0G | 20 pF | Murata, KEMET, Vishay | Crystal load caps (one per XTAL pin) |
| Electrolytic | 10 µF | Nichicon, Panasonic | Bulk decoupling on VCC (absorbs transients) |
| Ceramic, X7R | 100 nF | Murata, KEMET | Hall sensor output filtering (optional) |

**Standard datasheets:** See supplier websites (DigiKey, Mouser) for exact part numbers and derating curves.

### Resistors

| Resistor Value | Typical Manufacturer | Purpose | Tolerance |
|:----------|:----------|:---------|:----------|
| 220 Ω, 1/4W | Carbon film, metal film | LED series current limiting | ±5% (standard) |
| 10 kΩ, 1/4W | Carbon film, metal film | Optional RESET pull-up | ±5% |

## LEDs

| Component | Type | Typical Manufacturer | Datasheet Notes |
|:----------|:------|:----------|:----------|
| 5mm LED, Red | Standard | Kingbright, Dialight | Fwd voltage ~2.0V @ 10mA; Abs max ~30mA; rise time ~10ns |
| 5mm LED, Green | Standard | Kingbright, Dialight | Fwd voltage ~2.2V @ 10mA; Abs max ~30mA |

**Typical datasheet:** [Kingbright 5mm LED](https://www.kingbrightusa.com/images/pagefiles/File/PDFs/01-21_7000.pdf)

**Key sections:**
- Absolute maximum ratings (current, voltage, temperature)
- Electro-optical characteristics (forward voltage, luminous intensity)
- Safe operating area

## Power Supply & Connections

| Component | Typical Specs | Notes |
|:----------|:----------|:---------|
| USB 5V Power Supply | 5.0V ±5%, 500mA – 2A | Regulated; suitable for breadboard prototyping |
| Slip Ring Connector | 2–10 rings, 22–26 mm diameter | Enables power/data to rotating arm |
| IC Socket, 28-pin DIP | Standard | For safe chip insertion/removal |

## Application References

### ATmega328P Configuration

**For this project, these sections are critical:**

1. **Section 7: External Interrupts**
   - INT0 configuration: EICRA (external interrupt control register)
   - ISC01:00 = 11 (rising edge trigger on PD2)
   - EIMSK (external interrupt mask register)

2. **Section 15: Timer/Counter1**
   - 16-bit counter, CTC mode: TCCR1B[WGM13:12] = 01
   - Compare match: OCR1A (output compare register)
   - TIMSK1: OCIE1A bit enables compare interrupt

3. **Section 28: Electrical Characteristics**
   - VCC: 4.5–5.5 V (nominal 5.0 V)
   - I/O current per pin: ±40 mA typical
   - Total I/O current (all pins): ±200 mA typical

### Crystal Oscillator Design

**From ATmega328P datasheet, Figure 15-1 (external clock input):**
- Load capacitance: 20 pF typical for 16 MHz
- Capacitors should be ceramic (NP0/C0G) for temperature stability
- Place crystal close to MCU pins (minimize trace length to XTAL1/XTAL2)

### Hall Sensor Circuit Design

**From A3144 datasheet, Figure 5:**
- Output can connect directly to TTL/CMOS logic input (no external comparator needed)
- Internal pull-up (~10k) on open-drain output
- Bypass capacitor (100 nF) recommended near output pin
- Magnet distance: 3–10 mm typical for reliable triggering

## Online Resources

| Resource | URL | Notes |
|:----------|:------|:---------|
| Microchip AVR Microcontroller Datasheets | https://www.microchip.com/design-centers/8-bit/avr/ | Official source for ATmega328P |
| Allegro Hall Sensors | https://www.allegromicro.com/en/Products/Hall-Effect-Sensors | Official A3144 documentation |
| Arduino ATmega328P Pinout | https://www.arduino.cc/en/Hacking/PinMapping328P | Useful cross-reference for pin numbering |
| AVR-GCC Manual | https://gcc.gnu.org/onlinedocs/gcc/AVR-Options.html | Compiler settings for AVR |
| AVRfreaks Forum | https://www.avrfreaks.net/ | Community discussions on AVR design |

## How to Use These Datasheets

1. **Before building:** Review the electrical characteristics and pin configurations to verify component compatibility.
2. **During firmware development:** Reference the timer and interrupt sections to understand register bit definitions.
3. **Troubleshooting:** Use the "Typical Operating Characteristics" graphs (timing, voltage, current) to diagnose issues.
4. **Design review:** Confirm that power supply voltage, decoupling, and crystal loading meet specification.

## Quick Links for Key Sections

### ATmega328P
- **Pin Configuration:** Datasheet Table 1-1 (page 2)
- **Port Descriptions:** Section 14.2 (I/O Ports)
- **INT0 Configuration:** Section 7.1 (External Interrupts)
- **Timer1 CTC Mode:** Section 15.9 (Clear Timer on Compare)
- **Prescaler Options:** Table 15-5 (Clock Select Bits)
- **Fuse Bits:** Section 28.2 (Low Fuse Byte details)

### A3144
- **Pin Diagram:** Figure 1 (8-pin package)
- **Operating Characteristics:** Table 1 (sensitivity vs. temperature)
- **Output Circuit:** Figure 4 (simplified internal circuit)
- **Application Example:** Figure 5 (with discrete comparator)

---

**Note:** Always download the latest version of datasheets from manufacturer websites. Component specifications may be updated or revised.
