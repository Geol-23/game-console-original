
/*
 * froggerbase.h
 *
 * Created: 6/10/2023 4:45:08 PM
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
 
#ifndef _FROGGERBASE_
#define _FROGGERBASE_

#define FROGGERENVL 36
#define COLLISIONCHARL 8
#define MOVETICKMAX 30
#define ANIMSPEEDTICK 100

uint8_t devMode;
uint8_t canMoveBool;
int8_t canMoveTick;
uint8_t froggerRunningBool;

surface_t frog;
surface_t froggerEnv;
char froggerEnvSprite[LCD_HEIGHT][FROGGERENVL];
int8_t frogVelVec[2];

uint8_t mode_FroggerBase();

void updateVehicles();
void spawnVehicles();

uint8_t handleInput();
void moveFrog();
void frogCheckBounds();
uint8_t frogCheckCollisions();
void onFrogDeathBase();
uint8_t frogcheckWin();
void onFrogWinBase();

void resetFrog();
void flashFrog();

void initializeFroggerBaseTimer();
void initializeFroggerBaseInterrupts();

#endif