/*
 * timer.h
 *
 * Created: 12/18/2026 6:35:39 PM
 *  Author: Mara
 */ 



#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void timerInit(void);
void timerStart(uint16_t seconds);
void timerPause(void);
void timerResume(void);
void timerStop(void);

uint16_t timerGetRemaining(void);
uint8_t timerIsRunning(void);
uint8_t timerTakeFinished(void);

#endif
