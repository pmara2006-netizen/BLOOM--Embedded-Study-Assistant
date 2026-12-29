
#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>

#include "DISPLAY/display.h"
#include "BUTTONS/buttons.h"
#include "ADC/adc.h"
#include "TIMERS/timer.h"
#include "BUZZER/buzzer.h"
#include "LED/led.h"
#include "TEMPERATURE/temperature.h"

// SESSION STATES
#define WAIT_STUDY    0
#define STUDY         1
#define WAIT_BREAK    2
#define BREAK         3
#define WAIT_NEXT     4
#define PAUSED_STUDY  5
#define PAUSED_BREAK  6

// DISPLAY MODES
#define MODE_TIMER       1
#define MODE_TEMPERATURE 2
#define MODE_HUMIDITY    3

// Built-in Arduino LED (D13)
#define LED_PIN PB5

// Current project state
uint8_t session = WAIT_STUDY;
uint8_t mode = MODE_TIMER;

// Timer durations (seconds)
uint16_t studyTime = 25 * 60;
uint16_t breakTime = 5 * 60;

// Original duration of the currently active timer
uint16_t activeTime = 0;


// INITIALIZATION
void projectInit(void)
{
	// Built-in LED D13
	DDRB |= (1 << LED_PIN);
	PORTB &= ~(1 << LED_PIN);

	displayInit();
	buttonsInit();
	ADC_Init();
	timerInit();
	buzzerInit();
	LED_Init();
	temperatureInit();

	sei();
}


// CHANGE DISPLAY MODE
void changeMode(void)
{
	mode++;

	if (mode > MODE_HUMIDITY)
	mode = MODE_TIMER;
}


// RESET SESSION
void resetSession(void)
{
	timerStop();

	session = WAIT_STUDY;
	activeTime = 0;

	// Reset flower LED brightness
	LED_SetBrightness(10);

	// Turn off built-in LED
	PORTB &= ~(1 << LED_PIN);
}


// SET BUTTON
void handleSetButton(void)
{
	if (mode != MODE_TIMER)
	return;

	switch (session)
	{
		case WAIT_STUDY:
		case WAIT_NEXT:

		studyTime = getSelectedTime();

		activeTime = studyTime;
		timerStart(studyTime);

		session = STUDY;

		PORTB &= ~(1 << LED_PIN);

		break;


		case STUDY:

		timerPause();
		session = PAUSED_STUDY;

		break;


		case PAUSED_STUDY:

		timerResume();
		session = STUDY;

		break;


		case WAIT_BREAK:

		breakTime = getSelectedTime();

		activeTime = breakTime;
		timerStart(breakTime);

		session = BREAK;

		PORTB &= ~(1 << LED_PIN);

		break;


		case BREAK:

		timerPause();
		session = PAUSED_BREAK;

		break;


		case PAUSED_BREAK:

		timerResume();
		session = BREAK;

		break;
	}
}


// TIMER FINISHED
void handleTimerFinished(void)
{
	// Turn on built-in LED
	PORTB |= (1 << LED_PIN);

	if (session == STUDY)
	{
		session = WAIT_BREAK;
	}
	else if (session == BREAK)
	{
		session = WAIT_NEXT;
	}

	// Play completion melody
	playMelody();
}


// UPDATE DISPLAY
void updateDisplay(void)
{
	if (mode == MODE_TIMER)
	{
		if (session == WAIT_STUDY ||
		session == WAIT_NEXT ||
		session == WAIT_BREAK)
		{
			displayTime(getSelectedTime());
		}
		else
		{
			displayTime(timerGetRemaining());
		}
	}

	else if (mode == MODE_TEMPERATURE)
	{
		displayTemperature(readTemperature());
	}

	else if (mode == MODE_HUMIDITY)
	{
		// Placeholder until humidity sensor is added
		displayNumber(3);
	}
}


// UPDATE WHITE LED BRIGHTNESS
void updateLED(void)
{
	if (activeTime == 0)
	{
		LED_SetBrightness(5);
		return;
	}

	uint16_t remaining = timerGetRemaining();

	uint16_t elapsed = activeTime - remaining;

	// Brightness increases from 5% to 100%
	uint8_t brightness =
	5 + ((uint32_t)elapsed * 95 / activeTime);

	LED_SetBrightness(brightness);
}


// MAIN
int main(void)
{
	projectInit();

	while (1)
	{
		// Check MODE button
		if (buttonPressed(BUTTON_MODE))
		{
			changeMode();
		}

		// Check RESET button
		if (buttonPressed(BUTTON_RESET))
		{
			resetSession();
		}

		// Check SET button
		if (buttonPressed(BUTTON_SET))
		{
			handleSetButton();
		}

		// Check whether timer has finished
		if (timerTakeFinished())
		{
			handleTimerFinished();
		}

		// Refresh display
		updateDisplay();

		// Refresh flower LED brightness
		updateLED();
	}
}
