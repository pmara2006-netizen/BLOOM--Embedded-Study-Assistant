/*
 * buttons.c
 *
 * Created: 12/18/2026 6:33:13 PM
 *  Author: Mara
 */ 

#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include "buttons.h"

void buttonsInit(void)
{
	// D2, D3 and D6 as inputs
	DDRD &= ~((1 << PD2) |
	(1 << PD3) |
	(1 << PD6));

	// Enable internal pull-ups
	PORTD |= (1 << PD2) |
	(1 << PD3) |
	(1 << PD6);
}

uint8_t buttonPressed(uint8_t button)
{
	uint8_t pin;

	if (button == BUTTON_MODE)
	pin = PD2;
	else if (button == BUTTON_SET)
	pin = PD3;
	else if (button == BUTTON_RESET)
	pin = PD6;
	else
	return 0;

	if (!(PIND & (1 << pin)))
	{
		_delay_ms(30);

		if (!(PIND & (1 << pin)))
		{
			while (!(PIND & (1 << pin)));
			_delay_ms(30);

			return 1;
		}
	}

	return 0;
}
