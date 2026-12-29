/*
 * adc.c
 *
 * Created: 12/18/2026 6:34:44 PM
 *  Author: Mara
 */ 


#include <avr/io.h>
#include <stdint.h>
#include "adc.h"

void ADC_Init(void)
{
	// AVCC reference, ADC0 (A0)
	ADMUX = (1 << REFS0);

	// Enable ADC, prescaler 128
	ADCSRA = (1 << ADEN) |
	(1 << ADPS2) |
	(1 << ADPS1) |
	(1 << ADPS0);
}

uint16_t ADC_Read(void)
{
	// Select ADC0
	ADMUX &= 0xF0;

	// Start conversion
	ADCSRA |= (1 << ADSC);

	while (ADCSRA & (1 << ADSC));

	return ADC;
}

uint16_t getSelectedTime(void)
{
	uint16_t value = ADC_Read();

	// Convert 0-1023 into 1-60 minutes
	uint16_t minutes =
	1 + ((uint32_t)value * 59 / 1023);

	return minutes * 60;
}
