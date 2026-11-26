
/*
 * mp3player.c
 *
 * Created: 18/10/2023 6:31:16 PM
 *  Author: Joel
 */ 

#include "mp3player.h"

uint8_t mode_MP3()
{
	uint8_t mp3Running = 1;
	_delay_ms(250);
	
	while (mp3Running)
	{
		if (Keypad.keyPressedBool)
		{
			switch (Keypad.currentKey)
			{
				case '1':
				{
					if (mp3Menu.yOffset >= 0)
					{
						playSong(MaryHadALittleLamb, 0);
						
					}
					break;
				}
				case '2':
				{
					if (mp3Menu.yOffset >= -1)
					{
						playSong(Death, 0);
						
					}
					break;
				}
				case '3':
				{
					playSong(Win, 0);
					break;
				}
				case '4':
				{
					playSong(BigWin, 0);
					break;
				}
				case '5':
				{
					if (mp3Menu.yOffset <= -1)
					{
						playSong(StarWars, 0);
											
					}
					break;	
				}
				case '6':
				{
					if (mp3Menu.yOffset <= -2)
					{
						playSong(Popcorn, 0);
					}
					break;
				}
				case '#':
				{
					if (mp3Menu.yOffset > -2)
					{
						clearScreen();
						mp3Menu.yOffset--;
						_delay_ms(150);
					}
					break;
				}
				
				case '*':
				{
					if (mp3Menu.yOffset < 0)
					{
						clearScreen();
						mp3Menu.yOffset++;
						_delay_ms(150);
					}
					break;
				}		
				case '0':
				{
					if (songPlayingBool)
					{
						stopSong();
						_delay_ms(150);
					} else {
						mp3Running = 0;
					}
					
				}
			} // END SWITCH
		} // END IF
		
		setRender(0);
		draw(&mp3Menu);
		setRender(1);
		
	}
	
	_delay_ms(250);
	return IDLE;
}
