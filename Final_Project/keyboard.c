
/*
 * keyboard.c
 *
 * Created: 25/09/2023 2:37:01 PM
 *  Author: Joel
 */ 

#include "keyboard.h"
/*
=================================
=		GLOBAL VARIABLES		=
=================================
*/
char frameSprite1[LCD_HEIGHT][1] =
{
{126},
{126},
{126},
{126}	
};

char frameSprite2[LCD_HEIGHT][1] =
{
{127},
{127},
{127},
{127}
};

surface_t frame1 = {frameSprite1[0], 4, 0, 1, LCD_HEIGHT};
surface_t frame2 = {frameSprite2[0], 15, 0, 1, LCD_HEIGHT};
surface_t number = {block[0], 11, 0, 3, 4};
surface_t note = {block[0], 6, 0, 3, 4};

uint8_t mode_KeyBoard()
{
	
	uint8_t _keyboardRunningBool = 1;
	
	// Wait a second so user has a chance to release the key
	clearScreen();
	_delay_ms(250);
	
	// Create the main loop for this function
	while (_keyboardRunningBool)
	{
		// Check if a key is pressed and if so handle it
		if (Keypad.keyPressedBool)
		{
			switch (Keypad.currentKey)
			{
				case '#':
				{
					soundOFF();
					clearScreen();
					_keyboardRunningBool = 0;
					break;
				}
				
				case '1':
				{
					drawNote(C, FOUR);
					soundON(C4_F);
					break;
				}
				case '2':
				{
					drawNote(D, FOUR);
					soundON(D4_F);
					break;
				}
				case '3':
				{
					drawNote(E, FOUR);
					soundON(E4_F);
					break;
				}
				case '4':
				{
					drawNote(F, FOUR);
					soundON(F4_F);
					break;
				}
				case '5':
				{
					drawNote(G, FOUR);
					soundON(G4_F);
					break;
				}
				case '6':
				{
					drawNote(A, FOUR);
					soundON(A4_F);
					break;
				}
				case '7':
				{
					drawNote(B, FOUR);
					soundON(B4_F);
					break;
				}
				case '8':
				{
					drawNote(C, FIVE);
					soundON(C5_F);
					break;
				}
				case '$':
				{
					soundOFF();
					clearScreen();
				}
				default:
				{
					soundOFF();
					clearScreen();
				}
			} // END SWITCH
		
		// If a key is not pressed clear the screen and turn off the sound
		} else {
			soundOFF();
			clearScreen();
	
		} // END IF
	} // END WHILE
	
	_delay_ms(250);
	return IDLE;
}

void drawNote(letter_t _note, letter_t _number)
// Draws note and framing to output buffer
{
	number.sprite = (char *)_number;
	note.sprite = (char *)_note;
	
	setRender(0);
	draw(&frame1);
	draw(&frame2);
	draw(&number);
	draw(&note);
	setRender(1);
}