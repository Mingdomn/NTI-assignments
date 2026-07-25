#ifndef DIO_H_
#define DIO_H_

#define NULL	((void *)(0))

#define true 1
#define false 0

typedef _Bool bool;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef unsigned long long u64;

typedef signed char s8;
typedef signed short s16;
typedef signed long s32;
typedef signed long long s64;

#define S64_MAX	0x7fffffffffffffff

_Static_assert(sizeof(u8) == 1 && sizeof(s8) == 1, "Size of u8/s8 not 1 byte");
_Static_assert(sizeof(u16) == 2 && sizeof(s16) == 2, "Size of u16/s16 not 2 bytes");
_Static_assert(sizeof(u32) == 4 && sizeof(s32) == 4, "Size of u32/s32 not 4 bytes");
_Static_assert(sizeof(u64) == 8 && sizeof(s64) == 8, "Size of u64/s64 not 8 bytes");

#define nitems(a)	(sizeof(a)/sizeof(a[0]))

#define GET_BIT(var, n)	(((var) >> (n)) & 1)

#define SET_BIT(var, n)	((var) |= 1 << (n))
#define TOGGLE_BIT(var, n)	((var) ^= 1 << (n))
#define CLR_BIT(var, n)	((var) &= ~(1 << (n)))

enum port {
	PORT_A = 0,
	PORT_B,
	PORT_C,
	PORT_D
};

enum dir {
	DIR_OUT,
	DIR_IN
};

#define DDR(r)	(*(volatile u8 *)(0x3a - (r) * 3u))
#define PORT(r)	(*(volatile u8 *)(0x3b - (r) * 3u))
#define PIN(r)	(*(volatile u8 *)(0x39 - (r) * 3u))

void DIO_SetPinValue(enum port p, u8 pin_no, u8 value);
u8 DIO_GetPinValue(enum port p, u8 pin_no);
void DIO_TogglePinValue(enum port p, u8 pin_no);
void DIO_SetPinDirection(enum port p, u8 pin_no, enum dir d);

void DIO_SetPortDirection(enum port p, u8 port_val);
void DIO_SetPortValue(enum port p, u8 port_val);
void DIO_TogglePortValue(enum port p);
u8 DIO_GetPortValue(enum port p);

#endif /* DIO_H_ */