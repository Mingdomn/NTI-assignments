#include "DIO.h"

void DIO_SetPinValue(enum port p, u8 pin_no, u8 value) {
	if (value == 0)
		CLR_BIT(PORT(p), pin_no);
	else
		SET_BIT(PORT(p), pin_no);
}

u8 DIO_GetPinValue(enum port p, u8 pin_no) {
	return GET_BIT(PIN(p), pin_no);
};

void DIO_TogglePinValue(enum port p, u8 pin_no) {
	TOGGLE_BIT(PORT(p), pin_no);
};

void DIO_SetPinDirection(enum port p, u8 pin_no, enum dir d) {
	if (d == DIR_IN) {
		CLR_BIT(DDR(p), pin_no);
		/* N.B: Sets pin to active low. */
		SET_BIT(PORT(p), pin_no);
	} else if (d == DIR_OUT)
		SET_BIT(DDR(p), pin_no);
}

void DIO_SetPortDirection(enum port p, u8 port_val) {
	for (int i = 0; i < 8; i++)
		DIO_SetPinDirection(p, i, GET_BIT(port_val, i) ? DIR_OUT : DIR_IN);
}

void DIO_SetPortValue(enum port p, u8 port_val) {
	PORT(p) = port_val;
};

void DIO_TogglePortValue(enum port p) {
	PORT(p) = ~PORT(p);
};

u8 DIO_GetPortValue(enum port p) {
	return PIN(p);
};