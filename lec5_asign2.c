#include <stdio.h>
#include <stdlib.h>

#include <limits.h>
#include <time.h>

#define nitems(a)	(sizeof(a)/sizeof(a[0]))

int main(void) {
	int grades[3][10], passed = 0, highest = INT_MIN, lowest = INT_MAX;
	float avg = 0;

	srand(time(NULL));

	printf("Classes:\n");
	for (int i = 0; i < nitems(grades); i++) {
		printf("\tClass %d: ", i + 1);
		for (int j = 0; j < nitems(grades[i]); j++) {
			grades[i][j] = (unsigned)rand() % 100;
			printf("%d ", grades[i][j]);

			avg += (float)grades[i][j] / (nitems(grades) * nitems(grades[i]));
			if (grades[i][j] >= 50)
				passed++;
			if (highest < grades[i][j])
				highest = grades[i][j];
			if (lowest > grades[i][j])
				lowest = grades[i][j];
		}
		printf("\n");
	}

	printf("Passed: %d, Failed: %d, Highest grade: %d, Lowest grade: %d, Average grade: %f\n",
	    passed, (int)(nitems(grades) * nitems(grades[0])) - passed, highest, lowest, avg);
}
