#include "display.h"
#include "font.h"
#include <avr/io.h>
#include <string.h>

/* Framebuffer: one byte per column, each bit maps to one LED on PORTB */
uint8_t framebuffer[FB_WIDTH];

void display_init(void) {
	/* PORTB (PB0-PB7) as output for LED column */
	DDRB = 0xFF;
	PORTB = 0x00;
}

void display_write_column(uint8_t col_data) {
	/* Write column data directly to PORTB */
	PORTB = col_data;
}

void display_render_message(const char *message) {
	display_clear();
	font_render_text(message, framebuffer, FB_WIDTH);
}

void display_clear(void) {
	memset(framebuffer, 0x00, FB_WIDTH);
}
