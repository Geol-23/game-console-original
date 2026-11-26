
/*
 * global.h
 *
 * Created: 25/09/2023 5:45:43 PM
 *  Author: Joel
 */ 
#include <stdint-gcc.h>

#ifndef _GLOBAL_
#define _GLOBAL_

#define F_CPU 16000000UL

uint8_t running;

enum states
{
	RESET,
	IDLE,
	FUNC1,
	FUNC2,
	FUNC3,
	FUNC4
} STATE;

#endif