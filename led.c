/*
 * led.c
 *
 * Created: 12/18/2026 6:51:23 PM
 *  Author: Mara
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "led.h"

#define LED_PIN PB1

volatile uint8_t ledBrightness = 10;
volatile uint8_t pwmCounter = 0;

void LED_Init(void)
{
	DDRB |= (1 << PB1);

	PORTB &= ~(1 << PB1);

	TCCR0A = (1 << WGM01);
	TCCR0B = 0;

	OCR0A = 99;

	TCNT0 = 0;

	TIFR0 = (1 << OCF0A);

	TIMSK0 |= (1 << OCIE0A);

	TCCR0B = (1 << CS01);
}

ISR(TIMER0_COMPA_vect)
{
	pwmCounter++;

	if (pwmCounter >= 50)
	pwmCounter = 0;

	if (pwmCounter < (ledBrightness / 2))
	PORTB |= (1 << PB1);
	else
	PORTB &= ~(1 << PB1);
}


void LED_SetBrightness(uint8_t brightness)
{
	if (brightness > 100)
	brightness = 100;

	ledBrightness = brightness;
}

void LED_Off(void)
{
	ledBrightness = 0;
	PORTB &= ~(1 << LED_PIN);
}

