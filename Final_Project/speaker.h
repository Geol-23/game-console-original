
/*
 * speaker.h
 *
 * Created: 21/09/2023 6:48:32 PM
 *  Author: Joel
 */ 

#include "global.h"

#include <stdint-gcc.h>
#include <avr/pgmspace.h>
#include <avr/iom328pb.h>
#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>
#include <avr/interrupt.h>

#ifndef _SPEAKER_
#define _SPEAKER_

typedef struct {
	uint16_t *tone;
	uint16_t *toneRef;	
	uint8_t *length;
	uint8_t *lengthRef;
	uint8_t bpm;
	} song_t;

enum tone
{
	REST = 10000,
	Gb3_F = 43243,
	G3_F = 40816,
	Ab3_F = 38526,
	A3_F = 36364,
	Bb3_F = 34335,
	B3_F = 32389,
	C4_F = 30518,
	D4_F = 27239,
	Eb4_F = 25713,
	E4_F = 24272,
	F4_F = 22910,
	Fs4_F = 21622, 
	G4_F = 20408,
	Ab4_F = 19263, 
	A4_F = 18182,
	Bb4_F = 17167, 
	B4_F = 16201,
	C5_F = 15289,
	Cs5_F = 14431,
	D5_F = 13628,
	Eb5_F = 12862,
	E5_F = 12135,
	F5_F = 11461,
	Fs5_F = 10811,
	G5_F = 10204,
	Gs5_F = 9631,
	A5_F = 9091,
	Ab5_F = 9639,
	Bb5_F = 8584,
	C6_F = 7648
};

enum beatLengths
{
	SEMIBREVE = 48,
	MINUM = 24,
	CROTCHET_DOT = 18,
	CROTCHET = 12,
	QUAVER = 6,
	TRIPLET = 4,
	SEMIQUAVER = 3,
	EOS = 0					// EOS = End Of Song
		
};

enum songs
{
	MaryHadALittleLamb,
	Death,
	Win,
	BigWin,
	StarWars,
	Popcorn
};

song_t *currentSong;
uint8_t songPlayingBool;

void soundON(uint16_t note);
void soundOFF();
void playSong(uint8_t name, uint8_t repeat);
void pauseSong();
void resumeSong();
void stopSong();

void initializeSpeakerTimer();
void initializeSpeakerInterrupts();

// Assets
uint16_t MaryHadALittleLambTones[27];
uint8_t MaryHadALittleLambLengths[27];
song_t MaryHadALittleLambSong;

uint16_t DeathSongTones[9];
uint8_t DeathSongLengths[9];
song_t DeathSong;

uint16_t WinSongTones[7];
uint8_t WinSongLengths[7];
song_t WinSong;

uint16_t StarWarsSongTones[67];
uint8_t StarWarsLengths[67];
song_t StarWarsSong;

uint16_t BigWinSongTones[30];
uint8_t BigWinSongLengths[30];
song_t BigWinSong;

uint16_t PopcornSongTones[117];
uint8_t PopcornSongLengths[117];
song_t PopcornSong;
#endif