#include <stdio.h>
#include <string.h>

#define BASE_SIZE	11

/* This only really works if the base is odd. */
_Static_assert(BASE_SIZE % 2 == 1, "BASE_SIZE should be odd");

int main(void) {
	char buf[BASE_SIZE + 1], *bufp = buf + sizeof(buf) - 1;

	buf[BASE_SIZE] = '\0';
	memset(buf, '*', sizeof(buf) - 1);
	for (int i = 1; i <= BASE_SIZE; i += 2) {
		printf("%*s", (BASE_SIZE - i) / 2, "");
		printf("%*s", i, bufp - i);
		printf("%*s\n", (BASE_SIZE - i) / 2, "");
	}
}
