
#include "global.h"

#include <atmel_start.h>
#include <stdint-gcc.h>
#include <stdio.h>
#include <avr/pgmspace.h>
#include <avr/iom328pb.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <math.h>
#include <lcd.h>

#include "keypad.h"
#include "renderer.h"
#include "animtbx.h"
#include "speaker.h"
#include "keyboard.h"
#include "froggerbase.h"
#include "froggerscore.h"
#include "mp3player.h"

// PIN DEFINITIONS:
//
// PD2 -- KEYPAD COL1 (left column)
// PD0 -- KEYPAD COL2 (center column)
// PD4 -- KEYPAD COL3 (right column)
// PD1 -- KEYPAD ROW1 (top row)
// PD6 -- KEYPAD ROW2 (second row)
// PD5 -- KEYPAD ROW3 (third row)
// PD3 -- KEYPAD ROW4 (fourth row)
// PB1 -- SPEAKER INPUT SIGNAL


// INITIALIZATION FUNCTIONS

void initInterrupts(); 
void initializeMicroprocessor();
uint8_t mode_Idle();

/*
----------------------------
		MAIN FUNCTION		
----------------------------
*/

int main(void)
{
	
	initializeMicroprocessor();

	//----------------------
	//		MAIN LOOP		
	//----------------------
	while (running)
	{		
		switch (STATE)
		{
			case RESET:
			{
				// Automatically sets state to idle
				STATE = IDLE;
				playSong(StarWars, 0);				
				break;
			}
				
			case IDLE:
			{
				// Renders the main menu to the LCD
				STATE = mode_Idle();
				break;
			}
			
			case FUNC1:
			{
				stopSong();
				STATE = mode_KeyBoard();
				clearScreen();
				mainMenu.yOffset = 0;
				break;
			}
				
			case FUNC2:
			{
				stopSong();
				STATE = mode_FroggerBase();
				clearScreen();
				mainMenu.yOffset = 0;
				break;
			}
			
			case FUNC3:
			{
				stopSong();
				STATE = mode_FroggerScore();
				clearScreen();
				mainMenu.yOffset = 0;
				break;
			}
			
			case FUNC4:
			{
				stopSong();
				STATE = mode_MP3();
				clearScreen();
				mainMenu.yOffset = 0;
				break;			
			}
		}
	}	
	return 0;
}












uint8_t mode_Idle()
{
	// Render the main menu
	setRender(0);
	draw(&mainMenu);
	setRender(1);
	
	// Change the state based on the current selected option
		switch (Keypad.currentKey)
		{
			case '1':
			{
				return FUNC1;
				break;
			}
			
			case '2':
			{
				return FUNC2;
				break;
			}
			
			case '3':
			{
				return FUNC3;
				break;
			}
			
			case '4':
			{
				return FUNC4;
				break;
			}
			
			case '#':
			{
				if (mainMenu.yOffset > -1)
				{
					clearScreen();
					mainMenu.yOffset--;
				}
				return IDLE;
				break;
			}
			
			case '*':
			{
				if (mainMenu.yOffset < 0)
				{
					clearScreen();
					mainMenu.yOffset++;
				}
				return IDLE;
				break;
			}
			
			default:
			{return IDLE;}
		}
}

void initializeMicroprocessor()
{
	// initialise MCU, drivers and middleware
	atmel_start_init();
	
	// Initialise the LCD
	lcd_init();
	lcd_home();
	
	// Initialise keypad, and the SPST switch port
	initializeKeypad();
	
	// Initialise the framerate timer
	initializeFrameRateTimer();
	
	// Initialise the renderer
	initializeRenderer();
	
	// Initialize the speaker timer
	initializeSpeakerTimer();
	
	initializeFroggerBaseTimer();
	
	initializeFroggerScoreTimer();
	
	// Wait a moment, then enable interrupts
	_delay_ms(1);
	initInterrupts();
}


void initInterrupts() {
		
	initializeFrameRateInterrupts();
	
	initializeFroggerBaseInterrupts();

	initializeFroggerScoreInterrupts();
	
	initializeKeypadInterrupts();
	
	sei();
}
