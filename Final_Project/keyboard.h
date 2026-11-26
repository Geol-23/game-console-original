
/*
 * keyboard.h
 *
 * Created: 25/09/2023 2:37:14 PM
 *  Author: Joel
 */ 

#include "global.h"
#include "speaker.h"
#include "renderer.h"
#include "animtbx.h"
#include "keypad.h"

#ifndef _KEYBOARD_
#define _KEYBOARD_

uint8_t mode_KeyBoard();

void handleVisuals();
void drawNote(letter_t note, letter_t num);


#endif