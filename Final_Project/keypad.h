/*
 * keypad.h
 *
 * Created: 13/09/2023 6:19:10 PM
 *  Author: Joel
 */ 
#include "global.h"

#include <stdint-gcc.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#ifndef _KEYPAD_
#define _KEYPAD_

typedef struct {
	char currentKey;		// The current keychar, $ for no key
	uint8_t keyPressedBool;	// 1 = key is pressed
	uint8_t edgeBool;		// 1 = rising, 0 = falling
	}keypad_t;

keypad_t Keypad;

void initializeKeypad();
uint8_t keypressed();
void readKeypad();

void initializeKeypadInterrupts();
#endif


