/*
 * led.h
 *
 * Created: 12/18/2026 6:52:31 PM
 *  Author: Mara
 */ 



#ifndef LED_H
#define LED_H

#include <stdint.h>

void LED_Init(void);
void LED_SetBrightness(uint8_t brightness);
void LED_Off(void);

#endif
