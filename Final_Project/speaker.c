
/*
 * speaker.c
 *
 * Created: 21/09/2023 6:48:44 PM
 *  Author: Joel
 */ 

#include "speaker.h"

float bte = 0;				// Beat Time Equivalent: the time in milliseconds for 1 semiquaver beat
uint8_t newSongBool;		// A boolean for keeping track if a new song needs to be played or if its okay to keep playing the current song
uint8_t repeatBool;			// A boolean to determine if the currently loaded song is to be played once or can be repeated
uint8_t songPlayingBool;	// A boolean to determine if a song is being played or not

void soundON(uint16_t note)
{
	// Set the value in OCR1A corresponding to the note frequency
	OCR1A = note;
	
	// Connect Timer/Counter unit 1 to the clock
	TCCR1B |= (1<<CS10);
}

void soundOFF()
{
	// Disconnect Timer/Counter unit 1 from the clock and reset OCR1A
	TCCR1B &= ~(1<<CS10);
	OCR1A = 0;
}

void playSong(uint8_t name, uint8_t repeat)
{
	// Keep tack that theres a new song and set the songPlayingBool
	newSongBool = 1;
	songPlayingBool = 1;
	repeatBool = repeat;
	
	switch (name)
	{
		case MaryHadALittleLamb:
		{
			currentSong = &MaryHadALittleLambSong;
			break;
		}
		case Death:
		{
			currentSong = &DeathSong;
			break;
		}
		case Win:
		{
			currentSong = &WinSong;
			break;
		}
		case BigWin:
		{
			currentSong = &BigWinSong;
			break;
		}
		case StarWars:
		{
			currentSong = &StarWarsSong;
			break;
		}
		case Popcorn:
		{
			currentSong = &PopcornSong;
			break;
		}
	}
	
	currentSong->tone = currentSong->toneRef;
	currentSong->length = currentSong->lengthRef;
	
	bte = 5000 / currentSong->bpm;
	
	// Enable interrupts, set the first tone and finally connect the clock to the timer/counter
	TIMSK1 |= (1<<OCIE1A);
	OCR1A = *(currentSong->tone);
	TCCR1B |= (1<<CS10);
}

void pauseSong()
{
	// Disable interrupts, empty OCR1A and clear the songPlayingBool
	TIMSK1 &= ~(1<<OCIE1A);
	OCR1A = 0;
	songPlayingBool = 0;
}


void resumeSong()
{
	// Reload tone before pause, enable interrupts, connect the clock and set the songPlayingBool
	OCR1A = *(currentSong->tone);
	TIMSK1 |= (1<<OCIE1A);
	TCCR1B |= (1<<CS10);
	songPlayingBool = 1;
}

void stopSong()
{
	// Disconnect the clock and reset the timer
	soundOFF();
	
	// Disable interrupts and clear the songPlayingBool
	TIMSK1 &= ~(1<<OCIE1A);
	songPlayingBool = 0;
}

void initializeSpeakerTimer()
{
	// Timer 1 is used 
	// Power on the timer and set the correct pin to ouput mode
	PRR0 &= ~(1<<PRTIM1);
	DDRB |= (1<<PB1);
	
	// Set the waveform mode as Fast PWM with toggling the output mode
	TCCR1A |= (1 << COM1A0) | (1 << WGM10) | (1 << WGM11);
	TCCR1B |= (1 << WGM12) | (1 << WGM13);
	OCR1A = 0;	
}

ISR(TIMER1_COMPA_vect)
{
	static float beatTime;
	
	// Handling if a new song is being played
	if (newSongBool)
	{
		newSongBool = 0;
		beatTime = 0.0;
	}
	
	// Adds the time since the last cycle to the current beat time
	// The result is in seconds, the 1000 is there to convert it to milliseconds 
	beatTime += 1000 * (((float) *(currentSong->tone)) / F_CPU);
	
	// Check if the current note is finished
	if (beatTime >= *(currentSong->length) * bte)
	{
		// If so reset the beatTime
		beatTime = 0;
		
		// Check if the next note is the end of the song
		if  (*(currentSong->length + 1) == EOS)
		{
			// If its the final note, repeat or completely stop the song
			if (repeatBool)
			{
				currentSong->tone = currentSong->toneRef;
				currentSong->length = currentSong->lengthRef;
				TCCR1B &= ~(1<<CS10);
				_delay_ms(7);
				TCCR1B |= (1<<CS10);
				OCR1A = *(currentSong->tone);
			} else {
				stopSong();
			}
		
		} else {
			// If its not the last note, set the next tone with a small gap to differentiate the differentiate notes
			currentSong->tone++;
			currentSong->length++;
			
			TCCR1B &= ~(1<<CS10);
			_delay_ms(7);
			TCCR1B |= (1<<CS10);
			OCR1A = *(currentSong->tone);
		}
		
		if (*(currentSong->tone) == REST)
		{
			TCCR1A &= ~(1<<COM1A0);
		} else if (*(currentSong->tone - 1) == REST)
		{
			TCCR1A |= (1 << COM1A0);
		}
			
	}
}


/*
=====================
=		ASSETS		=
=====================
*/

uint16_t MaryHadALittleLambTones[27] =
{
E4_F, D4_F, C4_F, D4_F, E4_F, E4_F, E4_F,
D4_F, D4_F, D4_F, E4_F, G4_F, G4_F,
E4_F, D4_F, C4_F, D4_F, E4_F, E4_F, E4_F, E4_F,
D4_F, D4_F, E4_F, D4_F, C4_F,
REST};

uint8_t MaryHadALittleLambLengths[27] =
{
CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET, MINUM,
CROTCHET, CROTCHET, MINUM	, CROTCHET, CROTCHET, MINUM,
CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET,
CROTCHET, CROTCHET, CROTCHET, CROTCHET, SEMIBREVE,
EOS};

song_t MaryHadALittleLambSong = {MaryHadALittleLambTones, MaryHadALittleLambTones, MaryHadALittleLambLengths, MaryHadALittleLambLengths, 160};



uint16_t DeathSongTones[9] = 
{
C5_F, B4_F, A4_F, G4_F, F4_F, E4_F, D4_F, C4_F, REST
};

uint8_t DeathSongLengths[9] = 
{
CROTCHET, SEMIQUAVER, SEMIQUAVER, SEMIQUAVER, SEMIQUAVER, SEMIQUAVER, SEMIQUAVER, SEMIQUAVER, EOS
};

song_t DeathSong = {DeathSongTones, DeathSongTones, DeathSongLengths, DeathSongLengths, 120};



uint16_t WinSongTones[7] = 
{
F4_F, G4_F, A4_F, C5_F, A4_F, C5_F, REST
};

uint8_t WinSongLengths[7] = 
{
QUAVER, QUAVER, QUAVER, CROTCHET, QUAVER, CROTCHET, EOS 	
};

song_t WinSong = {WinSongTones, WinSongTones, WinSongLengths, WinSongLengths, 180};
	


uint16_t StarWarsSongTones[67] = 
{
Bb5_F, Bb4_F, Bb4_F, Bb4_F, Bb4_F, Bb4_F, Bb4_F, //7
Bb4_F, Bb4_F, Bb4_F, F4_F, Eb5_F, F5_F, Eb5_F, Bb4_F, Bb4_F, F4_F, Eb5_F, //11
F5_F, Eb5_F, Bb4_F, Bb4_F, F4_F, Eb5_F, F5_F, Bb4_F, Bb4_F, Bb4_F, F4_F, F4_F, F4_F,//13

Bb4_F, F5_F, //2
Eb5_F, D5_F, C5_F, Bb5_F, F5_F, //5
Eb5_F, D5_F, C5_F, Bb5_F, F5_F, //5

Eb5_F, D5_F, Eb5_F, C5_F, F4_F, F4_F, F4_F, //7
Bb4_F, F5_F, //2
Eb5_F, D5_F, C5_F, Bb5_F, F5_F, //5

Eb5_F, D5_F, C5_F, Bb5_F, F5_F, //5
Eb5_F, D5_F, Eb5_F, C5_F, //4
REST};

uint8_t StarWarsLengths[67] = 
{
CROTCHET_DOT, SEMIQUAVER, SEMIQUAVER, CROTCHET, TRIPLET, TRIPLET, TRIPLET, //7
CROTCHET, SEMIQUAVER, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, //11
TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, SEMIQUAVER, SEMIQUAVER, TRIPLET, TRIPLET, TRIPLET, TRIPLET, //13

MINUM, MINUM, //2
TRIPLET, TRIPLET, TRIPLET, MINUM, CROTCHET, //5
TRIPLET, TRIPLET, TRIPLET, MINUM, CROTCHET, //5

TRIPLET, TRIPLET, TRIPLET, MINUM, TRIPLET, TRIPLET, TRIPLET, //7
MINUM, MINUM, //2
TRIPLET, TRIPLET, TRIPLET, MINUM, CROTCHET, //5

TRIPLET, TRIPLET, TRIPLET, MINUM, CROTCHET, //5
TRIPLET, TRIPLET, TRIPLET, MINUM, //4
EOS};

song_t StarWarsSong = {StarWarsSongTones, StarWarsSongTones, StarWarsLengths, StarWarsLengths, 108};



uint16_t BigWinSongTones[30] = 
{
G3_F, C4_F, E4_F, G4_F, C5_F, E5_F, G5_F, E5_F, REST,
Ab3_F, C4_F, Eb4_F, Ab4_F, C5_F, Eb5_F, Ab5_F, Eb5_F, REST,
Bb3_F, D4_F, F4_F, Bb4_F, D5_F, F5_F, Bb5_F, Bb5_F, Bb5_F, Bb5_F, C6_F,
REST};

uint8_t BigWinSongLengths[30] = 
{
TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, CROTCHET, QUAVER, QUAVER,
TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, CROTCHET, QUAVER, QUAVER,
TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, TRIPLET, CROTCHET, TRIPLET, TRIPLET, TRIPLET,
MINUM,
EOS};

song_t BigWinSong = {BigWinSongTones, BigWinSongTones, BigWinSongLengths, BigWinSongLengths, 116};



uint16_t PopcornSongTones[117] = 
{
B4_F, A4_F, B4_F, Fs4_F, E4_F, Fs4_F, B3_F, B4_F, A4_F, //9
B4_F, Fs4_F, E4_F, Fs4_F, B3_F, B4_F, Cs5_F, D5_F, Cs5_F, D5_F, B4_F, Cs5_F, B4_F, Cs5_F, A4_F, B4_F, A4_F, B4_F, G4_F, B4_F, B4_F, A4_F, //22
B4_F, Fs4_F, E4_F, Fs4_F, B3_F, B4_F, A4_F, B4_F, Fs4_F, E4_F, Fs4_F, B3_F, B4_F, Cs5_F, D5_F, Cs5_F, D5_F, B4_F, Cs5_F, B4_F, Cs5_F, A4_F, //22
B4_F, A4_F, B4_F, Cs5_F, D5_F, Fs5_F, E5_F, Fs5_F, D5_F, A4_F, D5_F, Fs4_F, Fs5_F, E5_F, Fs5_F, D5_F, A4_F, D5_F, Fs4_F, Fs5_F, Gs5_F, //21
A5_F, Gs5_F, A5_F, Fs5_F, Gs5_F, Fs5_F, Gs5_F, E5_F, Fs5_F, E5_F, Fs5_F, D5_F, Fs5_F, Fs5_F, E5_F, Fs5_F, D5_F, A4_F, D5_F, Fs4_F, Fs5_F, E5_F, //22
Fs5_F, D5_F, A4_F, D5_F, Fs4_F, Fs5_F, Gs5_F, A5_F, Gs5_F, A5_F, Fs5_F, Gs5_F, Fs5_F, Gs5_F, E5_F, Fs5_F, E5_F, D5_F, E5_F, Fs5_F, //20
REST};

uint8_t PopcornSongLengths[117] = 
{
CROTCHET, CROTCHET, CROTCHET, CROTCHET, QUAVER, CROTCHET_DOT, MINUM, CROTCHET, CROTCHET, //9
CROTCHET, CROTCHET, QUAVER, CROTCHET_DOT, MINUM, CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET_DOT, QUAVER, CROTCHET, CROTCHET, CROTCHET_DOT, QUAVER, CROTCHET, CROTCHET, CROTCHET, CROTCHET, MINUM, CROTCHET, CROTCHET, //22
CROTCHET, CROTCHET, QUAVER, CROTCHET_DOT, MINUM, CROTCHET, CROTCHET, CROTCHET, CROTCHET, QUAVER, CROTCHET_DOT, MINUM, CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET_DOT, QUAVER, CROTCHET, CROTCHET, CROTCHET_DOT, QUAVER, //22
CROTCHET, CROTCHET, CROTCHET, CROTCHET, MINUM, CROTCHET, CROTCHET, CROTCHET, CROTCHET, QUAVER, CROTCHET_DOT, MINUM, CROTCHET, CROTCHET, CROTCHET, CROTCHET,	QUAVER, CROTCHET_DOT, MINUM, CROTCHET, CROTCHET, //21
CROTCHET, CROTCHET, CROTCHET_DOT, QUAVER, CROTCHET, CROTCHET, CROTCHET_DOT, QUAVER, CROTCHET, CROTCHET, CROTCHET, CROTCHET, MINUM, CROTCHET, CROTCHET, CROTCHET, CROTCHET, QUAVER, CROTCHET_DOT, MINUM, CROTCHET, CROTCHET, //22
CROTCHET, CROTCHET, QUAVER, CROTCHET_DOT, MINUM, CROTCHET, CROTCHET, CROTCHET, CROTCHET, CROTCHET_DOT, QUAVER, CROTCHET, CROTCHET, CROTCHET_DOT, QUAVER, CROTCHET, CROTCHET, CROTCHET, CROTCHET, MINUM, //20
EOS};

song_t PopcornSong = {PopcornSongTones, PopcornSongTones, PopcornSongLengths, PopcornSongLengths, 240};