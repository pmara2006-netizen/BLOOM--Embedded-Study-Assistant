/*
 * buzzer.c
 *
 * Created: 12/18/2026 6:36:37 PM
 *  Author: Mara
 */ 


#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>
#include "buzzer.h"

volatile uint8_t buzzerActive = 0;

// Timer2 interrupt toggles D7
ISR(TIMER2_COMPA_vect)
{
	if (buzzerActive)
	PORTD ^= (1 << PD7);
}

void buzzerInit(void)
{
	// D7 output
	DDRD |= (1 << PD7);

	PORTD &= ~(1 << PD7);

	// Timer2 CTC mode
	TCCR2A = (1 << WGM21);
	TCCR2B = 0;

	TIMSK2 &= ~(1 << OCIE2A);
}

void buzzerTone(uint16_t frequency, uint16_t duration)
{
	if (frequency == 0)
	return;

	// Timer2 prescaler = 256
	uint32_t compareValue =
	(F_CPU / (2UL * 256UL * frequency)) - 1;

	if (compareValue > 255)
	compareValue = 255;

	OCR2A = (uint8_t)compareValue;

	// Reset Timer2 counter
	TCNT2 = 0;

	// Start Timer2
	TCCR2B = (1 << CS22) | (1 << CS21);

	buzzerActive = 1;
	PORTD &= ~(1 << PD7);

	TIMSK2 |= (1 << OCIE2A);

	for (uint16_t i = 0; i < duration; i++)
	{
		_delay_ms(1);
	}

	buzzerStop();
}

void buzzerStop(void)
{
	TIMSK2 &= ~(1 << OCIE2A);

	buzzerActive = 0;

	TCCR2B = 0;

	PORTD &= ~(1 << PD7);
}

void playMelody(void)
{
	buzzerTone(659, 90);  // E5
	_delay_ms(35);

	buzzerTone(622, 90);  // D#5
	_delay_ms(35);

	buzzerTone(659, 140); // E5
}