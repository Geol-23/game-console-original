/*
 * keypad.c
 *
 * Created: 13/09/2023 6:19:22 PM
 *  Author: Joel
 */ 

#include "keypad.h"

// Initialize the keypad data structure into a default state
keypad_t Keypad = {'$', 0, 0};

/*
------------------------------------
		INITIALIZE THE KEYPAD		
------------------------------------
*/

void initializeKeypad() {
	// Subroutine to set ports to required input and output states and enable pull up resistors for inputs
	// The configuration in this routine sets the columns of the keypad to outputs and at high voltage levels
	// The rows are set as inputs so when a button is pressed and the connection between layers is made, the 
	// change in voltage level is detected, an interrupt raised
	
	
	// Set the columns as output
	DDRD |= (1<<PD0) | (1<<PD2) | (1<<PD4) ;   // Set Port D pins 0, 2 and 4 as outputs (columns)
	
	// Set row pins to input mode
	DDRD &= ~(1<<PD1) & ~(1<<PD3) & ~(1<<PD5) & ~(1<<PD6); // Set PD1, PD3, PD5 and PD6 as inputs
	
	// Turn on the pull-up resistors for the input pins
	PORTD |= (1<<PD1) | (1<<PD3) | (1<<PD5) | (1<<PD6); // Turn on internal pull up resistors for PD3, PD4, PD5 and PD6
	
	// Initialise the column output pins low, so input low if contact made
	PORTD &= ~(1<<PD0) & ~(1<<PD2) & ~(1<<PD4); // set PD0, PD2 and PD4 low

}

/*
--------------------------------------------------
				READ THE KEYPAD
--------------------------------------------------
*/

void readKeypad() {
	// Identifies which key has been pressed on the keypad (assumes a key has been pressed)
	// Returns the key pressed as an ASCII number 0..9 or * or #
	// Returns $ if read was invalid
	
	uint8_t rowval;
	char keych = '$';
	
	PORTD &= ~(1<<PD2);            // Set PD2  low - to check column 1
	PORTD |= (1<<PD0) | (1<<PD4);  // Set  other two column pins high
	_delay_us(10);                // Short delay to allow signals to settle
	
	rowval = PIND & 0x6A;   // Read value from Port D pins and clear bits not associated with keypad row inputs
	
	switch(rowval) {
		case 0x68: keych = '1';		// 0x68 = 0110 1000
		break;
		case 0x2A: keych = '4';		// 0x2A = 0010 1010
		break;
		case 0x4A: keych = '7';		// 0x4A = 0100 1010
		break;
		case 0x62: keych = '*';		// 0x62 = 0110 0010
		break;
		default: keych = '$';
		break;
	}
	
	if (keych=='$') {                     // If no valid keypress detected
				
		PORTD &= ~(1<<PD0);					 // Set PD0 low - to check column 2
		PORTD |= (1<<PD2) | (1<<PD4);		// Set  other 2 high
		_delay_us(10);					   // Short delay to allow signals to settle
		
		rowval = PIND & 0x6A;			 // Read value from Port D pins and clear bits not associated with keypad row inputs
		
		// Check if rowval matches a key from this column
		
		switch(rowval) {
			case 0x68: keych = '2';		// 0x68 = 0110 1000
			break;
			case 0x2A: keych = '5';		// 0x2A = 0010 1010
			break;
			case 0x4A: keych = '8';		// 0x4A = 0100 1010
			break;
			case 0x62: keych = '0';		// 0x62 = 0110 0010
			break;
			default: keych = '$';
			break;
		}
		
	}
	
	if (keych=='$') {                      // If still no valid keypress detected	
		PORTD &= ~(1<<PD4);				// Set PD4 low - to check column 3
		PORTD |= (1<<PD2) | (1<<PD0);  // set  other 2 high
		_delay_us(10);				  // Short delay to allow signals to settle

		rowval = PIND & 0x6A;		// Read value from Port D pins and clear bits not associated with keypad row inputs
		
		// Check if rowval matches a key from this column

		switch(rowval) {
			case 0x68: keych = '3';		// 0x68 = 0110 1000
			break;
			case 0x2A: keych = '6';		// 0x2A = 0010 1010
			break;
			case 0x4A: keych = '9';		// 0x4A = 0100 1010
			break;
			case 0x62: keych = '#';		// 0x62 = 0110 0010
			break;
			default: keych = '$';
			break;
		}

	}
	
	if (keych != '$')  {     // If valid keypress detected
		Keypad.currentKey = keych;    // Update currentKey value
	}
	
	// Reset Port D back to low state
	PORTD &= ~((1<<PD2) | (1<<PD0) | (1<<PD4));
}

void initializeKeypadInterrupts()
{
	// Enable PORTD interrupts in the Pin Change Interrupt Control Register
	PCICR |= (1<<PCIE2);
	// Manipulation of the mask register to enable interrupts for all PORT D pins except PD7s
	PCMSK2 = (1<<PCINT22)|(1<<PCINT21)|(1<<PCINT20)|(1<<PCINT19)|(1<<PCINT18)|(1<<PCINT17)|(1<<PCINT16);
}

ISR(PCINT2_vect)
// Interrupt service routine for the keypad
{
	
	// Let the signal settle
	_delay_ms(1);
	
	// First check if the button is being pressed or released by checking for falling edge
	uint8_t _portD = (PIND & ((1<<PIND1)|(1<<PIND6)|(1<<PIND5)|(1<<PIND3)) & ~(1<<PIND7));
	Keypad.edgeBool = (_portD == 0b01101010);
	
	// If its a rising edge, that means the key has just been released
	// Clea the current key and clear the keyPressedBool
	if (Keypad.edgeBool)
	{
		Keypad.currentKey = '$';
		Keypad.keyPressedBool = 0;
	
	// If its a falling edge the key has been pressed
	// Read the keypad and set the keyPressedBool
	} else {
		readKeypad();
		Keypad.keyPressedBool = 1;
	}	
	
	// Clear the interrupt flag register to account for switch bounce
	PCIFR = (1<<PCIF2);
}