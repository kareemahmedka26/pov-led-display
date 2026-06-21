#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

/*
 * Display framebuffer and LED output.
 *
 * Framebuffer is a column-major byte array where each byte represents
 * one vertical column of 8 LEDs (one bit per LED, PORTB format).
 */

#define FB_WIDTH 600  /* Total columns for message + padding */

extern uint8_t framebuffer[FB_WIDTH];

/* Initialize display (PORTB as output) */
void display_init(void);

/* Output one column to LEDs */
void display_write_column(uint8_t col_data);

/* Fill framebuffer with message */
void display_render_message(const char *message);

/* Clear framebuffer */
void display_clear(void);

#endif
