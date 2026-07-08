#include <stdio.h>

int main(void) {
	int x = 1, y = 2, z = 3;
	int *p = &x, *q = &y, *r = &z, *w;

	printf("x: %d, y: %d, z: %d, p: %p, q: %p, r: %p, *p: %d, *q: %d, *r: %d\n",
	    x, y, z, p, q, r, *p, *q, *r);

	printf("Swapping pointers.\n");
	w = r;
	r = p;
	p = q;
	q = w;

	printf("x: %d, y: %d, z: %d, p: %p, q: %p, r: %p, *p: %d, *q: %d, *r: %d\n",
	    x, y, z, p, q, r, *p, *q, *r);
}
