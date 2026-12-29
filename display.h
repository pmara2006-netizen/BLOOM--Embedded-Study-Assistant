/*
 * display.h
 *
 * Created: 12/18/2026 4:49:31 PM
 *  Author: Mara
 */ 

#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

void displayInit(void);
void displayNumber(uint16_t number);
void displayTime(uint16_t totalSeconds);
void displayTemperature(uint16_t temperature);

#endif