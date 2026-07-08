#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#define nitems(a)	(sizeof(a)/sizeof(a[0]))

void bubble_sort(int *arr, size_t len) {
	bool changed = false;

	for (size_t i = 0; i < len - 1;) {
		if (arr[i] > arr[i + 1]) {
			arr[i] ^= arr[i + 1];
			arr[i + 1] ^= arr[i];
			arr[i] ^= arr[i + 1];

			changed = true;
		}

		if (i == len - 2 && changed) {
			changed = false;
			i = 0;

			continue;
		}

		i++;
	}
}

int main(void) {
	int arr[10];

	for (int i = 0; i < nitems(arr); i++) {
		printf("Enter number %d: ", i + 1);
		scanf("%d", &arr[i]);
	}

	bubble_sort(arr, nitems(arr));

	printf("Sorted array: \n");
	for (int i = 0; i < nitems(arr); i++)
		printf("%d ", arr[i]);
	printf("\n");
}
