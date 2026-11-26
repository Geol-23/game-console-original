
/*
 * animtbx.h
 *
 * Created: 15/09/2023 5:48:44 PM
 *  Author: Joel
 */ 
#include "global.h"

#include <util/delay.h>

#include "renderer.h"

#ifndef _ANIMTBX_
#define _ANIMTBX_

#define	ANIMSCREEN_WIDTH 24
#define ANIMSCREEN_HEIGHT 4

// This is the typedef for the alphanumerical symbols
typedef char letter_t[4][3];

letter_t block;
letter_t ONE;
letter_t TWO;
letter_t THREE;
letter_t FOUR;
letter_t FIVE;
letter_t SIX;
letter_t SEVEN;
letter_t EIGHT;
letter_t NINE;
letter_t ZERO;
letter_t C;
letter_t D;
letter_t E;
letter_t F;
letter_t G;
letter_t A;
letter_t B;
letter_t O;
letter_t EXL;

char animScreen[ANIMSCREEN_HEIGHT][ANIMSCREEN_WIDTH];

uint8_t transistionAnimation();

// Assets
surface_t mainMenu;
surface_t mp3Menu;

#endif