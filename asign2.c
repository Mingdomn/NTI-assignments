#include <stdio.h>

int main(void) {
	int x, y;

	/*
	 * I'm not sure what "calculate the area of a dynamic shape"
	 * means. Just calculate the area of a square given inputs.
	 */
	printf("Enter the width: ");
	scanf("%d", &x);

	printf("Enter the height: ");
	scanf("%d", &y);

	printf("The area is: %d\n", x * y);
}
