#include "timer.h"
#include "display.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/*
 * Rotation and column timing module.
 *
 * Hardware setup:
 *   - INT0 (PD2): Hall-effect sensor, one pulse per revolution (rising edge)
 *   - Timer1: 16-bit timer counting at F_CPU (16 MHz)
 *   - TCNT1 captures the count when INT0 fires, giving us the rotation period
 *
 * Timing design:
 *   - Measure TCNT1 on each INT0 interrupt to get ticks per revolution
 *   - Calculate: column_period_ticks = period / NUM_COLUMNS
 *   - Configure Timer1 CTC mode: OCR1A = column_period_ticks
 *   - Timer1 CTC ISR fires every column interval and outputs next column
 *
 * Example math (assuming 300 RPM, F_CPU = 16 MHz):
 *   - Period = 60 sec / 300 RPM = 0.2 sec = 200,000 ticks
 *   - Column period = 200,000 / 120 = 1,667 ticks (~104 µs)
 *   - Timer1 at F_CPU with OCR1A=1667 → CTC interrupt every ~104 µs
 */

/* State variables */
static volatile uint16_t rotation_period_ticks = 20000;  /* Initial estimate: ~300 RPM */
static volatile uint16_t column_period_ticks = 167;      /* rotation_period / NUM_COLUMNS */
static volatile uint8_t current_column = 0;
static volatile void (*column_callback)(uint8_t) = NULL;

/* INT0 ISR: Fired on rising edge of hall-effect sensor (once per revolution) */
ISR(INT0_vect) {
	/*
	 * Capture the current Timer1 count.
	 * This tells us how many ticks elapsed since the last revolution.
	 * TCNT1 is a 16-bit counter running at 16 MHz.
	 */
	uint16_t now = TCNT1;

	/*
	 * Update rotation period.
	 * Low-pass filter (IIR) to smooth out jitter:
	 * new_period = (7/8) * old_period + (1/8) * measured_period
	 */
	rotation_period_ticks = (rotation_period_ticks * 7 + now) / 8;

	/*
	 * Calculate the column period (ticks per angular column).
	 * This is the interval at which Timer1 CTC will fire to output each column.
	 */
	column_period_ticks = rotation_period_ticks / NUM_COLUMNS;

	/*
	 * Update Timer1 CTC register to the new column period.
	 * OCR1A will fire an interrupt every column_period_ticks.
	 */
	OCR1A = column_period_ticks;

	/*
	 * Reset column counter and Timer1 counter at start of new revolution.
	 */
	current_column = 0;
	TCNT1 = 0;
}

/* Timer1 CTC ISR: Fires at each column interval (120 times per revolution) */
ISR(TIMER1_COMPA_vect) {
	/*
	 * Output the current column from the framebuffer.
	 */
	if (current_column < FB_WIDTH) {
		display_write_column(framebuffer[current_column]);
	} else {
		display_write_column(0x00);  /* Blank column beyond message end */
	}

	/*
	 * Advance to the next column.
	 * Wrap around at NUM_COLUMNS to stay synchronized with rotation.
	 */
	current_column++;
	if (current_column >= NUM_COLUMNS) {
		current_column = 0;
	}

	/* Call user callback if registered */
	if (column_callback != NULL) {
		column_callback(current_column);
	}
}

void timer_init(void) {
	/*
	 * === INT0 Setup (Rotation Sensing) ===
	 * INT0 on PD2 (pin 4 of ATmega328P).
	 * Trigger on rising edge of hall-effect sensor.
	 */
	DDRD &= ~(1 << DDD2);  /* PD2 as input */
	PORTD &= ~(1 << PORTD2);  /* No pull-up */

	/* INT0 on rising edge */
	EICRA = (1 << ISC01) | (1 << ISC00);  /* ISC01:0 = 11b = rising edge */
	EIMSK = (1 << INT0);  /* Enable INT0 */

	/*
	 * === Timer1 Setup (Column Timing) ===
	 * 16-bit timer, CTC mode, prescaler = 1 (F_CPU = 16 MHz).
	 * Fires every column_period_ticks.
	 */

	/*
	 * TCCR1A: WGM11:10 = 00 (CTC mode part 1).
	 * TCCR1B: WGM13:12 = 01 (CTC mode part 2).
	 */
	TCCR1A = 0x00;  /* Normal mode (CTC config in TCCR1B) */

	/*
	 * TCCR1B: WGM13:12=01, CS2:0=001 (CTC mode, prescaler=1).
	 */
	TCCR1B = (1 << WGM12) | (1 << CS10);

	OCR1A = column_period_ticks;  /* CTC compare value */
	TIMSK1 = (1 << OCIE1A);  /* Enable CTC interrupt */

	/* Initialize TCNT1 */
	TCNT1 = 0;

	/* Enable global interrupts */
	sei();
}

uint16_t timer_get_period_ticks(void) {
	return rotation_period_ticks;
}

uint8_t timer_get_current_column(void) {
	return current_column;
}

void timer_set_column_callback(void (*callback)(uint8_t col)) {
	column_callback = callback;
}
