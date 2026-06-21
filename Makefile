# Makefile for POV LED Display (ATmega328P @ 16 MHz)
#
# Usage:
#   make build       - Compile firmware
#   make flash       - Flash to AVR (requires avrdude)
#   make fuse        - Program fuses for 16 MHz external crystal
#   make clean       - Remove build artifacts
#
# Configuration
MCU       = atmega328p
F_CPU     = 16000000
BAUD      = 115200
PROGRAMMER = usbasp
PORT      = /dev/ttyUSB0

# Toolchain
CC        = avr-gcc
OBJCOPY   = avr-objcopy
AVRDUDE   = avrdude
CFLAGS    = -mmcu=$(MCU) -DF_CPU=$(F_CPU)UL -Wall -Wextra -Os -std=c99
LDFLAGS   = -mmcu=$(MCU)

# Fuse settings for ATmega328P with 16 MHz external crystal
# lfuse = 0xFF: External crystal, 16MHz, no clock division
# hfuse = 0xDE: BOD disabled (safe for development)
# efuse = 0x05: Default value (brown-out not used)
LFUSE     = 0xFF
HFUSE     = 0xDE
EFUSE     = 0x05

# Source files
SRC       = src/main.c src/timer.c src/display.c src/font.c
OBJ       = $(SRC:.c=.o)
ELF       = pov-display.elf
HEX       = pov-display.hex

# Targets
.PHONY: build flash fuse clean

build: $(HEX)

flash: $(HEX)
	$(AVRDUDE) -p $(MCU) -c $(PROGRAMMER) -U flash:w:$(HEX):i

# Program fuses (external 16 MHz crystal, BOD disabled)
fuse:
	$(AVRDUDE) -p $(MCU) -c $(PROGRAMMER) \
		-U lfuse:w:$(LFUSE):m \
		-U hfuse:w:$(HFUSE):m \
		-U efuse:w:$(EFUSE):m

# Build rules
$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -j .text -j .data $< $@

$(ELF): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

src/%.o: src/%.c include/%.h
	$(CC) $(CFLAGS) -I./include -c $< -o $@

# Special rule for main.c (no matching header required)
src/main.o: src/main.c
	$(CC) $(CFLAGS) -I./include -c $< -o $@

clean:
	rm -f $(OBJ) $(ELF) $(HEX)

# Print configuration for verification
config:
	@echo "MCU: $(MCU)"
	@echo "F_CPU: $(F_CPU) Hz"
	@echo "LFUSE: $(LFUSE)"
	@echo "HFUSE: $(HFUSE)"
	@echo "EFUSE: $(EFUSE)"
