#ifndef FONT_H
#define FONT_H

#include <stdint.h>
#include <avr/pgmspace.h>

/*
 * 5x7 bitmap font in PROGMEM.
 *
 * Each character is 5 bytes (5 columns × 7 bits per column).
 * Column is vertical (MSB = top, LSB = bottom).
 * Covers ASCII 32 (space) through 126 (~).
 */

extern const uint8_t PROGMEM font5x7[95][5];

/* Render text into framebuffer */
void font_render_text(const char *text, uint8_t *framebuffer, uint16_t fb_width);

#endif
