
/*
 * froggerscore.c
 *
 * Created: 9/10/2023 2:44:15 PM
 *  Author: Joel
 */ 

#include "froggerscore.h"

/*
=================================
=		GLOBAL VARIABLES		=
=================================
*/
uint8_t _enableAnimateScoreBool = 1;
uint8_t _homeFrogs = 0;
uint8_t _animTickScore = 0;
uint8_t _animSpeedScore = 75;

// Score variables
int16_t _score = 0;
uint8_t _scoreSpriteW = 6; 
uint8_t _scoreSpriteH = 2;
char _scoreSprite[2][6] = 
{
{'S', 'C', 'O', 'R', 'E', ':'},
{' ', '0', '0', '0', '0', ' '}	
};
surface_t _scoreSurface = {_scoreSprite[0], 7, 1, 6, 2}; // 10 16 16 1520
	
// Time variables
int8_t _time = 20;
uint8_t _timeTick = 100;
char _timeSprite[1][2] =
{
{'2', '0'}
};
surface_t _timeSurface = {_timeSprite[0], 18, 3, 2, 1};
	
// Countdown surfaces
surface_t _countdownSurface3 = {THREE[0], 20, 0, 3, 4};
surface_t _countdownSurface2 = {TWO[0], 35, 0, 3, 4};	
surface_t _countdownSurface1 = {ONE[0], 50, 0, 3, 4};	
surface_t _countdownSurfaceG = {G[0], 5, 0, 3, 4};
surface_t _countdownSurfaceO = {O[0], 9, 0, 3, 4};		
surface_t _countdownSurfaceEXL = {EXL[0], 12, 0, 3, 4};	
		
uint8_t mode_FroggerScore()
{
	// General initialization of dependencies
	clearScreen();
	srand(time(NULL));
	froggerRunningBool = 1;
	canMoveBool = 1;
	canMoveTick = 0;
	
	_delay_ms(250);
	newGameScore();
	
	// Enable animations and animation interrupts
	TCCR4B |= (1<<CS41);
	TIMSK4 |= (1<<OCIE4A);
	
	/*
	=============================
	=		MAIN GAME LOOP		=
	=============================
	*/
	while (froggerRunningBool)
	{
		// Check for user input and handle it
		if (handleInput())
		{
			// Update the score based on the frog's movement
			if (frogVelVec[1] == -1)
			{
				_score += 20;
			} else if (frogVelVec[1] == 1)
			{
				_score -= 20;
			}
			
			// Clamp the score
			_score = (_score > 0) ? _score : 0;
			
			// Update the frog's position only if theres a movement input
			moveFrog();
		}
		

		
		// Check if the frog has collided with anything and handle appropriately 12 16 16 1240
		if ((frogCheckCollisions() || (_time <= 0)) && devMode)
		{
			onFrogDeathScore();
		} 
		
		// Check that the frog has made it to the home row
		if (frogcheckWin())
		{
			onFrogWinScore();
		}
		
		// If the timer is ready, update the vehicles
		if (_enableAnimateScoreBool)
		{
			_enableAnimateScoreBool = 0;
			updateVehicles();
			spawnVehicles();
		}	
		
		// Render everything
		updateTimeSprite();
		updateScoreSprite();
		setRender(0);
		draw(&froggerEnv);
		draw(&frog);
		draw(&_timeSurface);
		setRender(1);
		
	}
	
	// Clean up
	clearHomeFrogs();
	TCCR4B &= ~(1<<CS41);
	TIMSK4 &= ~(1<<OCIE4A);
	
	_delay_ms(250);
	return IDLE;
}

void clearHomeFrogs()
{
	froggerEnvSprite[0][12] = ' ';
	froggerEnvSprite[0][17] = ' ';
	froggerEnvSprite[0][22] = ' ';
}

void updateScoreSprite()
// Converts the currently stored score from an integer and loads it into the _scoreSprite
{
	// Temporarily store the score and initialize counter and digit
	uint16_t temp = _score;
	uint8_t digit;
	uint8_t i = 0;
	
	// Loop through each digit in the score and convert it to a char
	while (temp != 0)
	{
		digit = temp % 10;
		_scoreSprite[1][_scoreSpriteW - 2 - i] = digit + '0';
		temp = temp/10;
		i++;
	}
	
	if (i == 0)
	{
		_scoreSprite[1][1] = '0';
		_scoreSprite[1][2] = '0';
		_scoreSprite[1][3] = '0';
		_scoreSprite[1][4] = '0';
	}
}

void displayScore()
{
	updateScoreSprite();
	setRender(0);
	draw(&_scoreSurface);
	setRender(1);
	_score = 0;
}

void updateTimeSprite()
{
	int8_t temp = _time;
	uint8_t digit;
	uint8_t i = 0;
	
	while (i < 2)
	{
		digit = temp % 10;
		_timeSprite[0][2 - 1 - i] = digit + '0';
		temp = temp/10;
		i++;
	}
	
	if (i == 0)
	{
		_timeSprite[0][0] = '0';
		_timeSprite[0][1] = '0';

	}
}

void onFrogDeathScore()
{
	// Disable vehicle animation
	TIMSK4 &= ~(1<<OCIE4A);
			
	// Play the death chime
	playSong(Death, 0);
			
	// Flash the frogs visibility while death song is playing
	while (songPlayingBool)
	{
		flashFrog();
	}
	
	displayScore();
	_delay_ms(2000);
	
	// Reset position, score and home row frogs
	newGameScore();
			
	// Enable vehicle animation again
	TIMSK4 |= (1<<OCIE4A);
}

void onFrogWinScore()
{
	// Disable vehicle animation
	TIMSK4 &= ~(1<<OCIE4A);
			
	// Play the win song
	playSong(Win, 0);
	while (songPlayingBool)
	{}
	// Keep track of the number of frogs in the home row
	_homeFrogs++;
	
	// Increment the score based on the time
	_score += 20 * _time;
	_time = 20;	
		
	// If there are not enough home frogs add them, else the player wins overall
	if (_homeFrogs < 3)
	{
		// Add a frog to the home row
		froggerEnvSprite[frog.yOffset][frog.xOffset + 8] = '&';
			
		// Reposition the frog
		resetFrog();	
			
	} else {
		// There is is big win so add 500 pts to score and update visuals
		clearHomeFrogs();
		_score += 500;
		displayScore();
		
		// Play the win song and start a new game
		playSong(BigWin, 0);
		while (songPlayingBool) {}
		newGameScore();
	}
	
	// Enable vehicle animation again
	TIMSK4 |= (1<<OCIE4A);
}

void newGameScore()
{
	resetFrog();
	clearHomeFrogs();
	_time = 20;
	_score = 0;
	_homeFrogs = 0;
	countdown();	
}

void countdown()
{
	_countdownSurface3.xOffset = 20;
	_countdownSurface2.xOffset = 35;
	_countdownSurface1.xOffset = 50;
	
	for (uint8_t i = 0; i < 54; i++)
	{
		if (Keypad.keyPressedBool)
		{
			break;
		}
		setRender(0);
		draw(&_countdownSurface3);
		draw(&_countdownSurface2);
		draw(&_countdownSurface1);
		setRender(1);
		
		_delay_ms(150);
		
		_countdownSurface3.xOffset -= 1;
		_countdownSurface2.xOffset -= 1;
		_countdownSurface1.xOffset -= 1;
	}
	
	setRender(0);
	draw(&_countdownSurfaceG);
	draw(&_countdownSurfaceO);
	draw(&_countdownSurfaceEXL);
	setRender(1);
	_delay_ms(1000);
}

void initializeFroggerScoreTimer()
{
	// Turn on the timer
	PRR1 &= ~(1<<PRTIM4);
			
	// Set the waveform generation mode CTC
	TCCR4B |= (1<<WGM42);
			
	// Load resolution value into OCR4A
	OCR4A = 0x4E20;
}

void initializeFroggerScoreInterrupts()
{
	TIMSK4 |= (1 << OCIE4A);
}

ISR(TIMER4_COMPA_vect)
{
	// Decrement the time value and clamp it to zero
	_timeTick += 1;
	if (_timeTick > TIMETICKMAX)
	{
		_timeTick = 0;
		_time--;
	}
	_time = (_time < 0) ? 0 : _time;
	
	// Increment the animation tick
	_animTickScore++;
	
	// Decrement the move tick
	canMoveTick--;
	
	// If the threshold is met, reset it and enable animation updates
	if (_animTickScore > _animSpeedScore)
	{
		_animTickScore = 0;
		_enableAnimateScoreBool = 1;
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