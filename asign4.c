#include <stdio.h>
#include <string.h>

#ifndef __FreeBSD__
#include <stdio_ext.h>
#define fpurge __fpurge
#endif

#define nitems(a)	(sizeof(a)/sizeof(a[0]))

static const struct {
	const char *user_id;
	const char *pass;
} creds[] = {
	/* XXX
	 * Put underscores here because I'm lazy.
	 * scanf doesn't do whitespace...
	 */
	{ .user_id = "Ahmed", .pass = "1234_7788" },
	{ .user_id = "Amr", .pass = "5678_5566" },
	{ .user_id = "Wael", .pass = "9870_1122" },
};

int main(void) {
	char input[50];
	int idx;

start:
	printf("Enter the user id: ");
	scanf("%49s", input);

	/* We don't care about the rest of the input, purge it. */
	fpurge(stdin);

	for (idx = 0; idx < nitems(creds); idx++) {
		if (strcmp(input, creds[idx].user_id) == 0)
			break;
	}

	if (idx == nitems(creds)) {
		printf("Invalid user id \"%s\"\n", input);
		goto start;
	}

	printf("Enter the password: ");
	scanf("%49s", input);
	fpurge(stdin);

	if (strcmp(input, creds[idx].pass) != 0) {
		puts("Incorrect password.");
		goto start;
	}

	puts("Successfully logged in!");
}
