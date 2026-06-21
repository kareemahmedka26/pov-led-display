#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

/*
 * Timer and rotation sensing module for POV display.
 *
 * Design:
 * - INT0 (PD2) detects one magnet pass per revolution (rising edge)
 * - INT0 ISR captures Timer1 count to measure rotation period
 * - Timer1 CTC mode fires at each calculated column interval
 * - Column timing adapts automatically to measured RPM
 */

/* Configuration */
#define NUM_COLUMNS 120  /* Angular resolution: 360° / 120 = 3° per column */
#define COL_WIDTH 5      /* Font width: 5 pixels per character */

/* Public API */
void timer_init(void);
uint16_t timer_get_period_ticks(void);
uint8_t timer_get_current_column(void);
void timer_set_column_callback(void (*callback)(uint8_t col));

#endif
