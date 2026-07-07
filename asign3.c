#include <stdio.h>

int main(void) {
	for (;;) {
		int x, y;

		printf("Enter the first number: ");
		scanf("%d", &x);

		printf("Enter the second number: ");
		scanf("%d", &y);

		printf("Summation: %d\n", x + y);
	}
}
