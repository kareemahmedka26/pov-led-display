#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"
#include "display.h"

/*
 * POV LED Display Firmware
 *
 * A Persistence-of-Vision display driven by a spinning arm with 8 LEDs.
 * The arm rotation is sensed by a hall-effect switch, and a column of
 * pixels is refreshed every few degrees, painting text in the air.
 *
 * Main loop: render message, enable interrupts, let ISRs handle the rest.
 */

/* Message to display: change this string to display different text */
#define MESSAGE "KAREEM"

int main(void) {
	/*
	 * Initialize hardware:
	 *   - PORTB as output (LED column)
	 *   - INT0 for rotation sensing
	 *   - Timer1 for column timing
	 */
	display_init();
	timer_init();

	/*
	 * Render the message into the framebuffer.
	 * This fills the framebuffer with the bitmap columns of the message.
	 */
	display_render_message(MESSAGE);

	/*
	 * Main loop: The heavy lifting is done by ISRs.
	 * - INT0 ISR: measures rotation period and updates Timer1 compare value
	 * - Timer1 CTC ISR: outputs the next column to PORTB
	 *
	 * The firmware auto-adapts to varying RPM by measuring the actual
	 * rotation period each revolution and recalculating the column period.
	 *
	 * If you need to change the message at runtime, call:
	 *   display_render_message("NEW MESSAGE");
	 * This will overwrite the framebuffer on the next write.
	 */
	while (1) {
		/* All activity is interrupt-driven */
		__asm__("nop");
	}

	return 0;
}
