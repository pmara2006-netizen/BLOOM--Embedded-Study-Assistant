/*
 * timer.c
 *
 * Created: 12/18/2026 6:35:27 PM
 *  Author: Mara
 */ 


#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include "timer.h"

volatile uint16_t remainingTime = 0;
volatile uint8_t timerRunning = 0;
volatile uint8_t timerFinished = 0;

void timerInit(void)
{
	TCCR1A = 0;
	TCCR1B = 0;

	// CTC mode
	TCCR1B |= (1 << WGM12);

	// Prescaler 1024
	TCCR1B |= (1 << CS12) | (1 << CS10);

	// 1 second interrupt at 16 MHz
	OCR1A = 15624;

	// Enable Compare Match A interrupt
	TIMSK1 |= (1 << OCIE1A);
}

ISR(TIMER1_COMPA_vect)
{
	if (timerRunning && remainingTime > 0)
	{
		remainingTime--;

		if (remainingTime == 0)
		{
			timerRunning = 0;
			timerFinished = 1;
		}
	}
}

void timerStart(uint16_t seconds)
{
	uint8_t oldSREG = SREG;
	cli();

	remainingTime = seconds;
	timerFinished = 0;
	timerRunning = 1;

	SREG = oldSREG;
}

void timerPause(void)
{
	timerRunning = 0;
}

void timerResume(void)
{
	if (remainingTime > 0)
	timerRunning = 1;
}

void timerStop(void)
{
	uint8_t oldSREG = SREG;
	cli();

	timerRunning = 0;
	remainingTime = 0;
	timerFinished = 0;

	SREG = oldSREG;
}

uint16_t timerGetRemaining(void)
{
	uint16_t result;

	uint8_t oldSREG = SREG;
	cli();

	result = remainingTime;

	SREG = oldSREG;

	return result;
}

uint8_t timerIsRunning(void)
{
	return timerRunning;
}

uint8_t timerTakeFinished(void)
{
	uint8_t result;

	uint8_t oldSREG = SREG;
	cli();

	result = timerFinished;
	timerFinished = 0;

	SREG = oldSREG;

	return result;
}
