#define F_CPU 8000000UL
#include <util/delay.h>

#include "DIO.h"
#include "LCD.h"

void panic(u8 *str) {
	LCD_SendCommand(LCD_CMD_CLEARSCREEN);
	
	LCD_WriteString("Panic!");
	_delay_ms(100);
	
	LCD_SendCommand(LCD_CMD_CLEARSCREEN);
	LCD_WriteString(str);
	for(;;);
}

void assert(bool assertion, u8 *str) {
	if (!assertion)
		panic(str);
}