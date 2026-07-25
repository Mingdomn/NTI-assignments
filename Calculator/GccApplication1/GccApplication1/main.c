#define F_CPU 8000000UL
#include <util/delay.h>

#include "DIO.h"
#include "LCD.h"
#include "KEYPAD.h"
#include "ASSERT.h"

static u8 get_precedence(u8 op) {
	switch (op) {
	case '+':
	case '-':
		return 1;
	case '*':
		return 2;
	case '/':
		return 3;
	default:
		panic("get_prec: no op");
	}
}

static const u8 *s64_to_str(s64 val) {
	static u8 str[LCD_WIDTH];
	bool neg = false;
	s8 i;
	
	str[LCD_WIDTH - 1] = '\0';
	if (val < 0) {
		val = -val;
		neg = true;
	} else if (val == 0) {
		str[LCD_WIDTH - 2] = '0';
		return &str[LCD_WIDTH - 2];
	}
	
	for (i = LCD_WIDTH - 2; val != 0 && i >= 0; val /= 10)
		str[i--] = val % 10 + '0';
	
	if (i < 0 && val != 0)
		return NULL;
	
	if (neg) {
		if (i < 0)
			return NULL;
		
		str[i] = '-';
	} else
		i++;
		
	return &str[i];
}

static s64 calc(u8 *equ, u8 len) {
	/*
	 * It's probably overkill to make all
	 * of these VLAs 'len'...
	 * Hopefully the stack can take it.
	 */
	u8 operators[len];
	s8 ops_sz, nums_sz, out_sz = ops_sz = nums_sz = 0;
	struct {
		enum {
			TYPE_OP,
			TYPE_NUM
		} type;
		s64 val;
	} out[len];
	s64 nums[len];
	u8 *ans;

	for (int i = 0; i < len;) {
		bool neg = false;
		
		switch (equ[i]) {
		case '+':
		case '-':
			/* 
			 * If this is the first character, or the
			 * last one wasn't a number, treat this as
			 * the sign of the number.
			 */
			if (i == 0 || equ[i - 1] < '0' || equ[i - 1] > '9') {
				neg = equ[i++] == '-';
				break;
			}
		case '*':
		case '/':
			if (ops_sz == 0 || get_precedence(operators[ops_sz - 1]) <= get_precedence(equ[i])) {
				operators[ops_sz++] = equ[i++];
			} else {
				do {
					out[out_sz++] = (__typeof(out[0])){ TYPE_OP, operators[--ops_sz] };
					if (ops_sz == 0)
						break;
				} while (get_precedence(operators[ops_sz - 1]) > get_precedence(equ[i]));
				
				operators[ops_sz++] = equ[i++];
			}
			continue;
		}
		
		/* Parse the number. */
		out[out_sz].type = TYPE_NUM;
		out[out_sz].val = 0;
		for (; i < len && equ[i] <= '9' && equ[i] >= '0'; i++)
			out[out_sz].val = out[out_sz].val * 10 + (equ[i] - '0');
		if (neg)
			out[out_sz].val *= -1;
		out_sz++;
	}

	/* Empty the operator stack onto the output stack. */
	while (ops_sz > 0)
		out[out_sz++] = (__typeof(out[0])){ TYPE_OP, operators[--ops_sz] };

	for (u8 i = 0; i < out_sz; i++) {
		switch (out[i].type) {
		case TYPE_NUM:
			nums[nums_sz++] = out[i].val;
			break;
		case TYPE_OP:
			if (nums_sz < 2)
				goto syntax_err;
			nums_sz--;
			
			switch(out[i].val) {
			case '+':
				nums[nums_sz - 1] += nums[nums_sz];
				break;
			case '-':
				nums[nums_sz - 1] -= nums[nums_sz];
				break;
			case '*':
				nums[nums_sz - 1] *= nums[nums_sz];
				break;
			case '/': {
				bool neg = false;
				/*
				 * gcc-avr has a bug where it doesn't do
				 * signed 64-bit division properly if the
				 * dividend is negative. Just keep track
				 * of the sign manually to get around it.
				 */
				if (nums[nums_sz - 1] < 0) {
					nums[nums_sz - 1] *= -1;
					neg = true;
				}
				
				nums[nums_sz - 1] /= nums[nums_sz];
				if (neg)
					nums[nums_sz - 1] *= -1;
				break;
			}
			default:
				panic("Unknown op!");
			}
		}
	}
	
	assert(nums_sz == 1, s64_to_str(&ops_sz));
	return nums[0];
	
syntax_err:
	return S64_MAX;
}

int main(void) {
	u8 equ[LCD_WIDTH], i = 0;
	
	DIO_SetPortDirection(PORT_A, 0x00);
	DIO_SetPortDirection(PORT_C, 0xff);
	DIO_SetPortDirection(PORT_D, 0xff);
	
	LCD_Init();
	while (1) {
		s64 ans;
		
		for (u8 c = KEYPAD_GetInput(); c != KEY_EQ; c = KEYPAD_GetInput()) {
			if (c == KEY_CLR) {
				i = 0;
				LCD_SendCommand(LCD_CMD_CLEARSCREEN);
				continue;
			}
			 
			 /* Ignore any extra input. */
			 if (i != LCD_WIDTH) {
				equ[i++] = c;
				LCD_Write(c);
			 }

			 /* Wait a bit before getting input again. */
			 _delay_ms(20);
		}
		
		ans = calc(equ, i);
		
		LCD_SendCommand(LCD_CMD_CLEARSCREEN);
		if (ans == S64_MAX) {
			LCD_WriteString("Syntax error!");
		} else {
			const u8 *ans_str = s64_to_str(ans);
			
			if (ans_str == NULL)
				LCD_WriteString("Too large!");
			else {
				i = __builtin_strlen(ans_str);
				
				LCD_WriteString(ans_str);
				__builtin_memcpy(equ, ans_str, i);
			}
		}
	}
}

