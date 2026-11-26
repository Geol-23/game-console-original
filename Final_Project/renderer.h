/* 
 * renderer.h
 *
 * Created: 13/09/2023 6:17:47 PM
 *  Author: Joel
 */ 

#include <stdint-gcc.h>
#include <lcd.h>
#include <avr/interrupt.h>

#include "global.h"

#ifndef _RENDERER_
#define _RENDERER_

#define LCD_WIDTH 20
#define LCD_HEIGHT 4
#define RENDER_QUEUE_SIZE 20

typedef struct {
	char *sprite;
	int8_t xOffset;
	int8_t yOffset;
	uint8_t w;
	uint8_t h;
	} surface_t;
	
typedef struct {
	surface_t *_queue[RENDER_QUEUE_SIZE];
	uint8_t _queueCount;
	} render_queue_t;

char _outputBuffer[LCD_HEIGHT][LCD_WIDTH];
	
void _clearOutputBuffer();
void _updateOutputBuffer(surface_t surface);
void _updateOutputBufferPix(char character, uint8_t y, uint8_t x);

void draw(surface_t *surface);
void clearScreen();
void render();
void setRender(uint8_t enable);

void initializeRenderer();
void initializeFrameRateTimer();
void initializeFrameRateInterrupts();

#endif