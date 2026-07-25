#ifndef LCD_H_
#define LCD_H_

#define LCD_WIDTH	0x10

#define LCD_CMD_CLEARSCREEN				0b00000001
#define LCD_CMD_RETURNHOME				0b00000010
/* direction (d) and shift (s) */
#define LCD_CMD_ENTRYMODE(d, s)			(0b00000100 | (((d) ? 1 : 0) << 1) | ((s) ? 1 : 0))
/* display (d), cursor (c), and blinking of cursor (b) */
#define LCD_CMD_DISPLAYCTRL(d, c, b)	(0b00001000 | (((d) ? 1 : 0) << 2) | (((c) ? 1 : 0) << 1) | ((b) ? 1 : 0))
/* interface data length (l), display rows (n), and font type (f) */
#define LCD_CMD_FUNCSET(l, n, f)		(0b00100000 | (((l) ? 1 : 0) << 4) | (((n) ? 1 : 0) << 3) | (((f) ? 1 : 0) << 2))
/* set CGRAM address in counter */
#define LCD_CMD_SETCGRAMADDR(a)			(0b01000000 | ((a) & 0x1f))
/* set DDRAM address in counter */
#define LCD_CMD_SETDDRAMADDR(a)			(0b10000000 | ((a) & 0x3f))

void LCD_Init(void);
void LCD_SendCommand(u8 cmd);
void LCD_Write(u8 data);
void LCD_WriteString(u8 *str);

#endif /* LCD_H_ */