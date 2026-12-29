/*
 * temperature.c
 *
 * Created: 12/18/2026 7:34:45 PM
 *  Author: Mara
 */ 

#include <avr/io.h>
#include <stdint.h>
#include "temperature.h"

void temperatureInit(void)
{
	// AVcc as reference, ADC channel 1 (A1)
	ADMUX = (1 << REFS0) | 1;

	// Enable ADC, prescaler 128
	ADCSRA = (1 << ADEN) |
	(1 << ADPS2) |
	(1 << ADPS1) |
	(1 << ADPS0);
}

uint16_t readTemperature(void)
{
	ADMUX = (1 << REFS0) | 1;

	ADCSRA |= (1 << ADSC);

	while (ADCSRA & (1 << ADSC));

	uint16_t adcValue = ADC;

	// Convert ADC reading to degrees Celsius
	uint16_t temperature =
	((uint32_t)adcValue * 500UL) / 1024UL;

	return temperature;
}