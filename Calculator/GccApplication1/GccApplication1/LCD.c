#define F_CPU 8000000UL
#include <util/delay.h>

#include "DIO.h"
#include "LCD.h"

void LCD_Init(void) {
	/* Wait for power up. */
	_delay_ms(40);
	
	LCD_SendCommand(LCD_CMD_FUNCSET(1, 0, 1));
	_delay_ms(1);
	
	LCD_SendCommand(LCD_CMD_DISPLAYCTRL(1, 0, 0));
	_delay_ms(1);
	
	LCD_SendCommand(LCD_CMD_CLEARSCREEN);
	_delay_ms(15);
	
	LCD_SendCommand(LCD_CMD_ENTRYMODE(1, 0));
	_delay_ms(1);
}

void LCD_WriteString(u8 *str) {
	while (*str != '\0')
		LCD_Write(*(str++));
}

void LCD_Write(u8 data) {
	/* RS = 1, RW = 0 */
	DIO_SetPinValue(PORT_C, 6, 0);
	DIO_SetPinValue(PORT_C, 5, 1);
	
	DIO_SetPortValue(PORT_D, data);
	
	DIO_SetPinValue(PORT_C, 7, 1);
	_delay_ms(5);
	DIO_SetPinValue(PORT_C, 7, 0);
	_delay_ms(10);
}

void LCD_SendCommand(u8 cmd) {
	/* Reset RS and RW. */
	DIO_SetPinValue(PORT_C, 5, 0);
	DIO_SetPinValue(PORT_C, 6, 0);
	
	DIO_SetPortValue(PORT_D, cmd);
	
	DIO_SetPinValue(PORT_C, 7, 1);
	_delay_ms(5);
	DIO_SetPinValue(PORT_C, 7, 0);
	_delay_ms(10);
}