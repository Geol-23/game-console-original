
/*
 * froggerscore.h
 *
 * Created: 9/10/2023 2:44:28 PM
 *  Author: Joel
 */ 
#include "global.h"

#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <avr/iom328pb.h>
#include <stdlib.h>
#include <time.h>

#include "renderer.h"
#include "keypad.h"
#include "speaker.h"
#include "animtbx.h"
#include "froggerbase.h"


// #ifdef _FROGGERSCORE_
// #define _FROGGERSCORE_ 

#define TIMETICKMAX 100

uint8_t mode_FroggerScore();

void clearHomeFrogs();
void updateScoreSprite();
void displayScore();
void updateTimeSprite();

void onFrogDeathScore();
void onFrogWinScore();
void newGameScore();
void countdown();

void initializeFroggerScoreTimer();
void initializeFroggerScoreInterrupts();

/*#endif*/
