#define F_CPU 8000000UL
#include <util/delay.h>

#include "DIO.h"
#include "KEYPAD.h"

#include "LCD.h"

u8 KEYPAD_GetInput(void) {
	static const char buttons[4][4] = {
		{ KEY_CLR, '0', KEY_EQ, '+' },
		{ '1', '2', '3', '-' },
		{ '4', '5', '6', '*' },
		{ '7', '8', '9', '/' }
	};
	
	u8 val = '\0';
	
	/* Turn on all columns. */
	for (int i = 1; i <= 4; i++)
		DIO_SetPinValue(PORT_C, i, 1);
		
	while (val == '\0') {
		for (int i = 1; i <= 4; i++) {
			DIO_SetPinValue(PORT_C, i, 0);

			for (int j = 4; j <= 7; j++) {
				if (!DIO_GetPinValue(PORT_A, j)) {
					val = buttons[j - 4][i - 1];
					break;
				}
			}

			DIO_SetPinValue(PORT_C, i, 1);
			
			/* We found a key, stop the scan. */
			if (val != '\0')
				break;
		}
	}
	
	return val;
}