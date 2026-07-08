#include <stdio.h>

int get_max(int x, int y, int z, int w) {
	int max = x;

	if (max < y)
		max = y;
	if (max < z)
		max = z;
	if (max < w)
		max = w;

	return max;
}

int get_min(int x, int y, int z, int w) {
	int min = x;

	if (min > y)
		min = y;
	if (min > z)
		min = z;
	if (min > w)
		min = w;

	return min;
}

int main(void) {
	int nums[4];

	for (int i = 0; i < 4; i++) {
		printf("Enter number %d: ", i + 1);
		scanf("%d", &nums[i]);
	}

	printf("Maximum number is %d\nMinimum number is %d\n",
	    get_max(nums[0], nums[1], nums[2], nums[3]),
	    get_min(nums[0], nums[1], nums[2], nums[3]));
}
