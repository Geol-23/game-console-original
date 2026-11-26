
/*
 * froggerbase.c
 *
 * Created: 6/10/2023 4:45:21 PM
 *  Author: Joel
 */ 

#include "froggerbase.h"

/*
=================================
=		GLOBAL VARIABLES		=
=================================
*/
uint8_t _animTickBase = ANIMSPEEDTICK;
uint8_t _animSpeedBase;
uint8_t _enableAnimateBaseBool = 0;
uint8_t froggerRunningBool = 0;
char _collisionCharacters[COLLISIONCHARL] = {255, 219, '(', ')', ':', '{', '}', '&'};
uint8_t devMode = 1;	

// Frogger "gameboard" definition
char froggerEnvSprite[LCD_HEIGHT][FROGGERENVL] =
{
//B    1    2    3    4    5    6    7    8    9    10   11   12   13   14   15   16   17   18   19   20   21   22   23   24   25   26   27   28   29   30   31   32   33   34   B
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 255, 255, 255, 255, ' ', 255, 255, 255, 255, ' ', 255, 255, 255, 255, ' ', 255, 255, 255, 255, 255, ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '(', ':', ':', ' ', '{', 219, 219, 219, 219, ' ', '(', ':', ':', ' ', ' ', '(', ':', ':', ' ', ' ', '{', 219, 219, 219, 219, ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ':', ':', ')', ' ', 219, 219, 219, 219, '}', ' ', ' ', 219, 219, 219, 219, '}', ':', ':', ')', ':', ':', ')', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '}
};
surface_t froggerEnv = {froggerEnvSprite[0], -8, 0, FROGGERENVL , LCD_HEIGHT}; 

// Frog definition
char _frogSprite[1][1] = {{'&'}};
surface_t frog = {_frogSprite[0], 10, 3, 1, 1};	
int8_t frogVelVec[2] = {0, 0};
uint8_t canMoveBool;
int8_t canMoveTick;

uint8_t mode_FroggerBase()
// This is the main function which encapsulates all of the base frogger functionality
{
	// Some general initialization of dependencies
	clearScreen();
	srand(time(NULL));
	froggerRunningBool = 1;
	_animSpeedBase = ANIMSPEEDTICK;
	canMoveBool = 1;
	canMoveTick = 0;
	resetFrog();
	
	// Replace with transition animation
	_delay_ms(250);
	
	// Connect animation timer to clock and enable interrupts
	TCCR3B |= (1<<CS31);
	TIMSK3 |= (1<<OCIE3A);
	
	// Main game loop
	while (froggerRunningBool)
	{
		// Handling keyboard input
		if (handleInput())
		{
			moveFrog();
		}
		
		// Checking if the frog has collided with anything
		if (frogCheckCollisions() && devMode)
		{
			onFrogDeathBase();
		}
		
		// Check if the frog has won
		if (frogcheckWin())
		{
			onFrogWinBase();
		}
		
		if (_enableAnimateBaseBool)
		{
			_enableAnimateBaseBool = 0;
			updateVehicles();
			spawnVehicles();
		}
		
		// Draw the environment and sprites
		setRender(0);
		draw(&froggerEnv);
		draw(&frog);
		setRender(1);
	}
	
	// Disconnect timer from clock and disable interrupts
	TCCR3B &= ~(1<<CS31);
	TIMSK3 &= ~(1<<OCIE3A);
	
	_delay_ms(250);
	return IDLE;
}




void updateVehicles()
{
	// Shift the 2nd row to the left
	for (int8_t i = 0; i < FROGGERENVL - 1; i++)
	{
		froggerEnvSprite[1][i] = froggerEnvSprite[1][i + 1];
		
	}
	
	//Shift the 3rd row to the right
	for (int8_t i = FROGGERENVL - 1; i > 0; i--)
	{
		froggerEnvSprite[2][i] = froggerEnvSprite[2][i - 1];
	}
}

void spawnVehicles()
{
	// Upper row
	// Check that a new vehicle can be spawned
	if ((froggerEnvSprite[1][27] == ' ') && (froggerEnvSprite[1][28] == ' ') && (froggerEnvSprite[1][29] == ' '))
	{
		// Generate random offset, this is used for creating random sized gaps between vehicles
		uint8_t offset = rand() % 3;
		
		// Rand is again used to determine which vehicle will be spawned
		switch (rand() % 2)
		{
			case 0:
			{
				froggerEnvSprite[1][28 + offset] = '(';
				froggerEnvSprite[1][29 + offset] = ':';
				froggerEnvSprite[1][30 + offset] = ':';
				break;
			}
			case 1:
			{
				froggerEnvSprite[1][28 + offset] = '{';
				froggerEnvSprite[1][29 + offset] = 219;
				froggerEnvSprite[1][30 + offset] = 219;
				froggerEnvSprite[1][31 + offset] = 219;
				froggerEnvSprite[1][32 + offset] = 219;
				break;
			}
		}
	}
	
	// Lower row
	// Similar principles are used as in the top row, it is inverted because the other side of the board is considered
	if ((froggerEnvSprite[2][8] == ' ') && (froggerEnvSprite[2][7] == ' ') && (froggerEnvSprite[2][6] == ' '))
	{
		int8_t offset = rand() % 3;
		switch (rand() % 2)
		{
			case 0:
			{
				froggerEnvSprite[2][7 - offset] = ')';
				froggerEnvSprite[2][6 - offset] = ':';
				froggerEnvSprite[2][5 - offset] = ':';
				break;
			}
			case 1:
			{
				froggerEnvSprite[2][7 - offset] = '}';
				froggerEnvSprite[2][6 - offset] = 219;
				froggerEnvSprite[2][5 - offset] = 219;
				froggerEnvSprite[2][4 - offset] = 219;
				froggerEnvSprite[2][3 - offset] = 219;
				break;
			}
		}
	}
}

uint8_t handleInput()
// Return 1 if there was a movement input
// Return 0 if there was an invalid or non-movement input
{
	if (Keypad.keyPressedBool &&  canMoveBool)
	{
		switch (Keypad.currentKey)
		{
			case '*':
			{
				frogVelVec[0] = -1;
				return 1;
				break;
			}
			case '0':
			{
				frogVelVec[1] = 1;
				return 1;
				break;
			}
			case '#':
			{
				frogVelVec[0] = 1;
				return 1;
				break;
			}
			case '8':
			{
				frogVelVec[1] = -1;
				return 1;
				break;
			}
			case '1':
			{
				froggerRunningBool = 0;
				return 0;
				break;
			}
			case '2':
			{
				devMode ^= 1;
				return 0;
				break;
			}
		}
	} 
	return 0;
}

void moveFrog()
{
	// Integrate the velocity vectors
	frog.xOffset += frogVelVec[0];
	frog.yOffset += frogVelVec[1];
	// Reset the velocity vector
	frogVelVec[0] = 0;
	frogVelVec[1] = 0;
	
	canMoveBool = 0;
	canMoveTick = MOVETICKMAX;
	
	// Ensure the frog cannot leave the screen
	frogCheckBounds();
}

void frogCheckBounds()
{
	// Check that the frog is within the width of the LCD and adjust if not
	if (frog.xOffset >= LCD_WIDTH)
	{
		frog.xOffset = LCD_WIDTH - 1;
		
	} else if (frog.xOffset <= 0)
	{
		frog.xOffset = 0;
	}
	
	// Check that the frog is within the height of the LCD and adjust if not
	if (frog.yOffset >= LCD_HEIGHT)
	{
		frog.yOffset = LCD_HEIGHT - 1;
		
	} else if (frog.yOffset <= 0)
	{
		frog.yOffset = 0;
	}
}

uint8_t frogCheckCollisions()
{
	// For the given frog position, check if it's on top of any of the possible collision characters
	for (uint8_t i = 0; i < COLLISIONCHARL; i++)
	{
		if (_collisionCharacters[i] == froggerEnvSprite[frog.yOffset][frog.xOffset + 8])
		{
			return (uint8_t) 1;
		}
	}
	
	return (uint8_t) 0;
}

void onFrogDeathBase()
{
	// Disable vehicle animation
	TIMSK3 &= ~(1<<OCIE3A);
				
	// Play the death tune
	playSong(Death, 0);
				
	// Flash the frog while the song is playing and the reposition
	while (songPlayingBool)
	{
		flashFrog();
	}
	resetFrog();
	_animSpeedBase = ANIMSPEEDTICK;
				
	// Enable vehicle animation again
	TIMSK3 |= (1<<OCIE3A);
}

uint8_t frogcheckWin()
{
	// Check that the frog is one of the available spots on the home row
	if ((frog.yOffset == 0) && (froggerEnvSprite[frog.yOffset][frog.xOffset - froggerEnv.xOffset] != 255))
	{
		return (uint8_t) 1;
	}
	
	return (uint8_t) 0;
}

void onFrogWinBase()
{
	// Disable vehicle animation
	TIMSK3 &= ~(1<<OCIE3A);
			
	// Play the win tune
	playSong(Win, 0);
			
	// Wait for the song to finish then reposition frog and increase animation speed
	while (songPlayingBool)
	{}
	resetFrog();
	_animSpeedBase -= 15;
	
	// Enable vehicle animation again
	TIMSK3 |= (1<<OCIE3A);
}

void resetFrog()
{
	// Reset the frog position to its default
	frog.xOffset = 10;
	frog.yOffset = 3;
}

void flashFrog()
{
	// Just an animation function to flash the frog's visibility
	_frogSprite[0][0] = ' ';
	setRender(0);
	draw(&froggerEnv);
	draw(&frog);
	setRender(1);
	_delay_ms(300);
	
	_frogSprite[0][0] = '&';
	setRender(0);
	draw(&froggerEnv);
	draw(&frog);
	setRender(1);
	_delay_ms(300);
}

void initializeFroggerBaseTimer()
{
		// Turn on the timer
		PRR1 &= ~(1<<PRTIM3);
		
		// Set the waveform generation mode CTC
		TCCR3B |= (1<<WGM32);
		
		// Load resolution value into OCR3A
		OCR3A = 20000;
}

void initializeFroggerBaseInterrupts()
{
	// Enable interrupts for timer/counter 3
	TIMSK3 |= (1 << OCIE3A);
}

ISR(TIMER3_COMPA_vect)
{
	_animTickBase++;
	canMoveTick--;
	
	// Animate the vehicles
	if (_animTickBase > _animSpeedBase)
	{
		_animTickBase = 0;
		_enableAnimateBaseBool = 1;
	}
	
	// Handling movement delay
	if (canMoveTick <= 0)
	{
		canMoveTick = 0;
		canMoveBool = 1;
	}
	
	// Handling movement sound
	if (canMoveTick > 23)
	{
		soundON(F4_F);
	} else {
		soundOFF();
	}
}