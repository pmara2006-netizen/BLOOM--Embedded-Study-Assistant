/*
 * buttons.h
 *
 * Created: 12/18/2026 6:33:24 PM
 *  Author: Mara
 */ 



#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>

#define BUTTON_MODE  0
#define BUTTON_SET   1
#define BUTTON_RESET 2

void buttonsInit(void);
uint8_t buttonPressed(uint8_t button);

#endif
