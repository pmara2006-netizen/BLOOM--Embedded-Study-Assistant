/*
 * display.c
 *
 * Created: 12/18/2026 4:50:19 PM
 *  Author: Mara
 */ 

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "display.h"

#define CLK PD4
#define DIO PD5

// Segment codes for digits 0-9
const uint8_t digits[10] =
{
	0x3F, 0x06, 0x5B, 0x4F, 0x66,
	0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

// Generate START condition
void start(void)
{
	DDRD |= (1 << CLK) | (1 << DIO);

	PORTD |= (1 << CLK) | (1 << DIO);
	_delay_us(5);

	PORTD &= ~(1 << DIO);
	_delay_us(5);

	PORTD &= ~(1 << CLK);
}

// Generate STOP condition
void stop(void)
{
	DDRD |= (1 << CLK) | (1 << DIO);

	PORTD &= ~(1 << CLK);
	PORTD &= ~(1 << DIO);

	_delay_us(5);

	PORTD |= (1 << CLK);
	_delay_us(5);

	PORTD |= (1 << DIO);
	_delay_us(5);
}

// Send one byte and read ACK
uint8_t writeByte(uint8_t data)
{
	for (uint8_t i = 0; i < 8; i++)
	{
		PORTD &= ~(1 << CLK);

		if (data & 0x01)
		{
			DDRD &= ~(1 << DIO);
			PORTD |= (1 << DIO);
		}
		else
		{
			DDRD |= (1 << DIO);
			PORTD &= ~(1 << DIO);
		}

		_delay_us(5);

		PORTD |= (1 << CLK);
		_delay_us(5);

		data >>= 1;
	}

	// Read ACK
	PORTD &= ~(1 << CLK);

	DDRD &= ~(1 << DIO);
	PORTD |= (1 << DIO);

	_delay_us(5);

	PORTD |= (1 << CLK);
	_delay_us(5);

	uint8_t ack = !(PIND & (1 << DIO));

	PORTD &= ~(1 << CLK);

	return ack;
}

// Initialize display
void displayInit(void)
{
	DDRD |= (1 << CLK);
	DDRD &= ~(1 << DIO);

	PORTD |= (1 << CLK) | (1 << DIO);

	// Data command: automatic address increment
	start();
	writeByte(0x40);
	stop();

	// Display ON, brightness level 7
	start();
	writeByte(0x8F);
	stop();
}

// Display a number from 0 to 9999
void displayNumber(uint16_t number)
{
	if (number > 9999)
	number = 9999;

	uint8_t values[4];

	values[0] = digits[(number / 1000) % 10];
	values[1] = digits[(number / 100) % 10];
	values[2] = digits[(number / 10) % 10];
	values[3] = digits[number % 10];

	// Set display address to first digit
	start();
	writeByte(0xC0);

	for (uint8_t i = 0; i < 4; i++)
	{
		writeByte(values[i]);
	}

	stop();
}

void displayTime(uint16_t totalSeconds)
{
	uint8_t minutes = totalSeconds / 60;
	uint8_t seconds = totalSeconds % 60;

	uint8_t values[4];

	values[0] = digits[minutes / 10];
	values[1] = digits[minutes % 10] | 0x80; // Colon
	values[2] = digits[seconds / 10];
	values[3] = digits[seconds % 10];

	start();
	writeByte(0x40);
	stop();

	start();
	writeByte(0xC0);

	for (uint8_t i = 0; i < 4; i++)
	{
		writeByte(values[i]);
	}

	stop();
}

void displayTemperature(uint16_t temperature)
{
	uint8_t displayDigits[4];

	displayDigits[0] = 0x00;
	displayDigits[1] = digits[2];
	displayDigits[2] = digits[9];
	displayDigits[3] = 0x63;

	start();
	writeByte(0x40);
	stop();

	start();
	writeByte(0xC0);

	for (uint8_t i = 0; i < 4; i++)
	writeByte(displayDigits[i]);

	stop();

	start();
	writeByte(0x8F);
	stop();
}
