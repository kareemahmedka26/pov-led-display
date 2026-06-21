# Bill of Materials (BOM)

Complete parts list for building a POV LED display system.

## Microcontroller & Support

| Item | Part Number | Qty | Supplier | Price (est.) | Notes |
|:-----|:------------|:---:|:---------|:-------------|:------|
| ATmega328P (DIP-28) | ATMEGA328P-PU | 1 | DigiKey, Mouser, AliExpress | $2–5 | 8-bit AVR @ 20 MHz max; running at 16 MHz in this design |
| Crystal Oscillator, 16 MHz | HC-49/S 16MHz | 1 | DigiKey, Mouser | $0.50–1 | ±10 ppm tolerance or better; 20 pF load cap |
| Capacitor, 20 pF (ceramic) | C0603C200J5G | 2 | DigiKey, Mouser | $0.10 | Load caps for crystal (one per pin) |
| Capacitor, 10 µF (electrolytic) | UPW1H100MDD | 1 | DigiKey, Mouser | $0.20 | Bulk decoupling near MCU VCC |
| Capacitor, 0.1 µF (ceramic) | GRM033R61A104KA01L | 3 | DigiKey, Mouser | $0.10 | Decoupling (one per power pin group) |
| Resistor, 10 kΩ | CFR-25JR-1010K | 1 | DigiKey, Mouser | $0.05 | RESET pull-up (optional but recommended) |

## Hall Effect Sensor

| Item | Part Number | Qty | Supplier | Price (est.) | Notes |
|:-----|:------------|:---:|:---------|:-------------|:------|
| Hall Sensor (A3144 Analog) | A3144SUA-T | 1 | DigiKey, AliExpress | $0.50–2 | Outputs analog voltage proportional to field; sensitivity ~40 mV/mT; easily driven with comparator or direct to logic input |
| Neodymium Magnet, ½"×¼" | N52-058-002 | 1 | Amazon, AliExpress, eBay | $2–5 | Strength ≥ N52; ~0.5 T surface field; triggers hall sensor reliably at 3–5 mm |
| Capacitor, 100 nF (bypass hall sensor) | C0603X7R1V104K | 1 | DigiKey, Mouser | $0.10 | Clean signal from hall sensor |

## LED Output (Column)

| Item | Part Number | Qty | Supplier | Price (est.) | Notes |
|:-----|:------------|:---:|:---------|:-------------|:------|
| LED, 5mm Red | WL-33SURD-20 | 8 | DigiKey, Mouser, AliExpress | $0.10–0.30 | Common anode; forward voltage ~2.0V @ 10 mA |
| Resistor, 220 Ω (current limit) | CFR-25JR-220 | 8 | DigiKey, Mouser | $0.05 | Limits LED current to ~15 mA @ 5V |

**LED Configuration Notes:**
- Common **cathode** (shared GND) for simplicity
- Each LED driven HIGH via PORTB with series 220Ω resistor
- Total LED current per column: ~120 mA (all 8 LEDs on)
- Peak power: 0.6W (manageable with regulated supply)

## Development Board (Alternative: Breadboard + Crystal)

If building from discrete components:

| Item | Part Number | Qty | Supplier | Price | Notes |
|:-----|:------------|:---:|:---------|:-------|:------|
| Breadboard (830 holes) | MB-102 | 1 | Amazon, AliExpress | $5 | Solderless for prototyping |
| Jumper Wires | Pre-made assortment | 1 | Amazon | $5 | 22 AWG, male–male, male–female |
| IC Socket, 28-pin | 28-Pin DIP | 1 | DigiKey, Mouser | $0.30 | Allows chip removal/reuse |

**Or:** Use a commercial Arduino-compatible dev board (ATmega328P variant, ~$5–10) and reprogram it (requires removing Arduino bootloader).

## Mechanical & Structural

| Item | Part Number | Qty | Supplier | Price | Notes |
|:-----|:------------|:---:|:---------|:-------|:------|
| Skateboard Bearing (8mm bore) | ABEC-5 608RS | 1 | AliExpress, Amazon | $2–5 | Lightweight spindle for arm rotation |
| Carbon Fiber Rod (Ø 3 mm, 300 mm) | CF-Rod-3x300 | 1 | eBay, specialty retailers | $5–10 | Arm material (or use stiff wire, 3D-printed arm) |
| Neodymium Magnet Mounts | Magnet mount | 1 | 3D-print or hot-glue | — | Secure magnet to arm/shaft |
| M3 Threaded Rod & Nuts | M3×50mm | 2 pairs | Hardware store | $2 | Spindle shaft (or use existing motor shaft) |
| Coupling (D-shaft, 3mm) | 3mm-3mm coupling | 1 | AliExpress | $2 | If using motor; couples shaft to spindle |

## Power Supply

| Item | Part Number | Qty | Supplier | Price | Notes |
|:-----|:------------|:---:|:---------|:-------|:------|
| USB 5V Power Supply (1A+) | Generic USB adapter | 1 | Amazon | $5–10 | Stable 5V, ~500 mA sufficient for LEDs @ 10 mA each |
| Slip Ring, 2-ring (Ø 22mm) | KY-009 / equivalent | 1 | AliExpress | $8–15 | Transfers 5V + GND to rotating arm |
| Power Barrel Connector (5.5×2.1mm) | PJ-002A | 1 | DigiKey, AliExpress | $0.50 | Standard DC connector |

**Alternative (no slip ring):** Light arm with on-arm battery (coin cell or small LiPo); wireless communication for message updates (future enhancement).

## Programming & Testing

| Item | Part Number | Qty | Supplier | Price | Notes |
|:-----|:------------|:---:|:---------|:-------|:------|
| USB AVR Programmer (USBASP) | USBASP-Compatible | 1 | AliExpress, eBay | $3–8 | Flashes MCU via ICSP (6-pin connector) |
| 6-pin ICSP Header | 2.54mm 1×6 header | 1 | DigiKey, Mouser | $0.20 | For programming connection |
| Jumper Cables (6-pin to DuPont) | ICSP jumper kit | 1 | AliExpress | $2 | Connects programmer to MCU |
| USB Micro Cable | Standard USB-A to Micro | 1 | Any | $2 | For USBASP connection to computer |

## Optional Enhancements

| Item | Part Number | Qty | Supplier | Price | Notes |
|:-----|:------------|:---:|:---------|:-------|:------|
| DC Motor, 3000–6000 RPM | TT Motor 3-6V | 1 | AliExpress, Adafruit | $5–10 | Drives the arm at constant speed |
| Motor Driver, L298N | L298N module | 1 | AliExpress | $3 | PWM speed control for motor |
| Button (momentary push) | 6×6 mm tactile | 1 | Any electronics supplier | $0.20 | For manual speed control (if UART added) |
| Frequency Counter | Digital multimeter or dedicated | 1 | AliExpress, Harbor Freight | $10–30 | Verify crystal frequency (optional) |

## Enclosure & Mounting

| Item | Part Number | Qty | Supplier | Price | Notes |
|:-----|:------------|:---:|:---------|:-------|:------|
| 3D Printing Filament (PLA) | Black PLA 1 kg | 1 | Amazon, AliExpress | $15–20 | For 3D-printed arm, housing, mounts |
| M3 Screws & Spacers | Assortment | 1 | Hardware store | $5 | Secure components to chassis |

## Estimated Project Cost

| Category | Est. Cost |
|:---------|:----------|
| **Core Electronics** (MCU, crystal, caps, resistors, LEDs) | $15–25 |
| **Sensors & Power** (hall sensor, magnet, slip ring) | $10–20 |
| **Mechanical** (bearing, rod, mounts) | $10–20 |
| **Programming** (USBASP, cables) | $5–15 |
| **Optional Extras** (motor, enclosure, diagnostics) | $20–50 |
| **TOTAL (minimal system)** | **$40–60** |
| **TOTAL (with motor & enclosure)** | **$80–120** |

## Supplier Recommendations

- **US/EU:** DigiKey, Mouser (fast shipping, quality parts)
- **Budget:** AliExpress, Amazon (slower but cheap)
- **Prototyping kits:** Adafruit, SparkFun

## Notes

1. **Part numbers** are representative; equivalent alternatives exist (e.g., different LED colors, different capacitor values within tolerance).
2. **Prices** are approximate and vary by quantity, supplier, and region.
3. **ATmega328P:** Ensure you get the **P** variant (18 I/O pins) not the **PB** (fewer pins). The **-PU** suffix indicates DIP packaging (ideal for breadboard).
4. **Crystal:** Must be 16 MHz with good tolerance; 20 pF load cap standard. Some crystals list 8 pF or 15 pF load cap; check the datasheet and adjust caps if needed.
5. **Hall sensor:** The A3144 is a comparator-output type (direct logic-level output). The analog Hall sensor (A1301, etc.) requires an external comparator for digital logic; keep it simple with the A3144.

## Recommended Procurement Strategy

1. **Start with a dev board** (e.g., Arduino Uno or ATmega328P breadboard kit) to test firmware without soldering.
2. **Add hall sensor + magnet** to test rotation sensing.
3. **Build LED column on breadboard** (8 LEDs + resistors).
4. **Test on lab rig** (manual spinning or small motor).
5. **Once working, migrate to custom PCB** or final breadboard layout (optional).
