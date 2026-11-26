/*
 * renderer.c
 *
 * Created: 13/09/2023 6:18:24 PM
 *  Author: Joel
 
 This "library" that contains the code for the rendering pipeline. Other modules use this file as a means of interacting with the LCD in
 a safe, readable way which is abstracted from the lower level code, alleviating the headache of controlling it on a lower level in other 
 modules. 
 
 Timer/Counter unit 0 is dedicated to maintaining the frame rate
 
 */ 

#include "renderer.h"

// The output buffer is the 2D array that literally represents the lcd
// By changing the characters in the buffer the state rendered to the lcd will change
// The output buffer is rendered on every frame update
char _outputBuffer[LCD_HEIGHT][LCD_WIDTH] = 
{
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '}};
	
// A simple empty sprite used to clear the output buffer
char _emptyBufferSprite[LCD_HEIGHT][LCD_WIDTH] = 
{
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '}};	
surface_t _emptyBuffer = {_emptyBufferSprite[0], 0, 0, LCD_WIDTH, LCD_HEIGHT};											 
	
// Miscelaneous global variables											 
render_queue_t _renderQueue;								 
uint8_t _tick = 0;
uint8_t _canRenderBool = 0;

void _clearOutputBuffer()
// By using 2D looping techniques and writing the value at each address
// to ' ' the buffer is effectively wiped
{
	for (uint8_t y = 0; y < LCD_HEIGHT; y++)
	{
		for (uint8_t x = 0; x < LCD_WIDTH; x++)
		{
			_outputBuffer[y][x] = ' ';
		}
	}
}

void _updateOutputBuffer(surface_t surface)
/*
This is the central function of the rendering pipeline. 
By using 2D looping techniques each position in the surface.sprite attribute is transferred to the outputBuffer
the offsets are used to position the surface relative to the top left corner of the LCD
*/
{
	// Calculating the vertical bounds for the outer loop
	int8_t yBoundU = surface.h + surface.yOffset;
	int8_t yLimU = (LCD_HEIGHT > yBoundU) ? yBoundU : LCD_HEIGHT;
	int8_t yLimL = (surface.yOffset < 0) ? 0 : surface.yOffset;
	
	// Calculating the horizontal bounds for the inner loop
	int8_t xBoundU = surface.w + surface.xOffset;
	int8_t xLimU = (LCD_WIDTH > xBoundU) ? xBoundU : LCD_WIDTH;
	int8_t xLimL = (surface.xOffset < 0) ? 0 : surface.xOffset;
	
	for (int8_t y = yLimL; y < yLimU ; y++)
	{
		for (int8_t x = xLimL; x < xLimU; x++)
		{
			// Transferring each value from the surface to the output buffer
			_outputBuffer[y][x] = *(surface.sprite + (y - surface.yOffset)*surface.w + x - surface.xOffset);
		}
	}
}

void _updateOutputBufferPix(char character, uint8_t y, uint8_t x)
// This function just updates a single value in the output buffer by taking the
// character to be inserted and the location where it is to be inserted
{
	_outputBuffer[y][x] = character;
}

void draw(surface_t *surface)
// This function takes a surface type pointer and adds it to the render queue
{
	// Check that the surface isn't aready in the queue
	for (uint8_t i = 0; i < _renderQueue._queueCount; i++)
	{
		if (_renderQueue._queue[i] == surface)
		{
			return;
		}
	}
	
	// Check that the render queue isn't full and add the surface if it isn't
	if (_renderQueue._queueCount < RENDER_QUEUE_SIZE)
	{
		_renderQueue._queue[_renderQueue._queueCount] = surface;
		_renderQueue._queueCount++;
		
	} else {
		return;
	}
	
	
}

void clearScreen()
{
	// Simply adds the empty buffer to the first position in the queue and resets the queue counter
	setRender(0);
	_renderQueue._queue[0] = &_emptyBuffer;
	_renderQueue._queueCount = 1;
	setRender(1);
}

void render()
// It is called on every frame update interrupt (refer to frameRateTimer ISR)
// Simply writes each element in the _outputBuffer to the LCD
{
	for (uint8_t y = 0; y < LCD_HEIGHT; y++)
	{
		for (uint8_t x = 0; x < LCD_WIDTH; x++)
		{
			lcd_goto_position(y, x);
			lcd_write_data(_outputBuffer[y][x]);
		}
	}
}

void setRender(uint8_t enable)
{
	// This is used to control when the renderer can render
	// This stops render being called halfway through a draw call
	_canRenderBool = enable;
}

void initializeRenderer()
{
	_renderQueue._queueCount = 0;
}

void initializeFrameRateTimer()
{
	// This function is used to initialize the clock used to maintain a constant frame rate
	// This allows the CPU to handle other game-play related things instead of waiting
	
	// 16 Mhz clock
	// Use TC0 - 8bit timer
	// TARGET FPS = 30
	// 20 ticks per frame
	// 1 tick = 600 Hz
	// OCR0 = 104d = 68h
	// Use a pre-scaler of 256 and rely on Output Compare A Flag to update tick
	
	// CS0[2:0] = 100
	// WGM0[2:0] = 000
	
	// Turn on the timer
	PRR0 &= ~(1<<PRTIM0);
	
	// Set the waveform generation mode
	TCCR0A |= (1<<WGM01);
	
	// Set the pre-scaler
	TCCR0B |= (1<<CS12);
	
	// Load resolution value into OCR0A
	OCR0A = 0x68;

	
}

void initializeFrameRateInterrupts()
// This function (as the name implies) enables interrupts to be serviced for the timer
{
	TIMSK0 |= (1 << OCIE0A);
}

ISR(TIMER0_COMPA_vect)
// Every time before the timer resets it calls this ISR which will render the current output buffer to the LCD
// It either increments the tick, or if the tick >= 20 it renders and resets the tick if it can render
{
	
	// Allows the render process to be interrupted by other interrupts aside from itself
	// This is necessary due to the high latency
	TIMSK0 &= ~(1 << OCIE0A);
	sei();
	
	// Check if it can render
	if ((_tick >= 20) &&  _canRenderBool) 
	{
		// If so update the _outputBuffer, render and reset variables
		for (uint8_t i = 0; i < _renderQueue._queueCount; i++)
		{
			_updateOutputBuffer(*(_renderQueue._queue[i]));
		}
		render();
		_renderQueue._queueCount = 1;
		_tick = 0;
		_canRenderBool = 0;
		
	} else {
		_tick++;
		
	}
	
	// Enable render interrupts again
	TIMSK0 |= (1 << OCIE0A);
}