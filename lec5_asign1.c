#include <stdio.h>

#define nitems(a)	(sizeof(a)/sizeof(a[0]))

int main(void) {
	int vals[10], min, max;

	for (int i = 0; i < nitems(vals); i++) {
		printf("Enter number %d: ", i + 1);
		scanf("%d", &vals[i]);
	}

	max = min = vals[0];
	for (int i = 1; i < nitems(vals); i++) {
		if (max < vals[i])
			max = vals[i];
		if (min > vals[i])
			min = vals[i];
	}

	printf("minimum: %d, maximum: %d\n", min, max);
}
