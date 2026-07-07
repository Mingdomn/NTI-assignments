#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

union operation {
	struct {
		int operands[2];
		int (*op_func)(int, int);
	} op_2;

	struct {
		int operand;
		int (*op_func)(int);
	} op_1;
};

int op_add(int num1, int num2) {
	return num1 + num2;
}

int op_sub(int num1, int num2) {
	return num1 - num2;
}

int op_mul(int num1, int num2) {
	return num1 * num2;
}

int op_div(int num1, int num2) {
	return num1 / num2;
}

int op_and(int num1, int num2) {
	return num1 & num2;
}

int op_or(int num1, int num2) {
	return num1 | num2;
}

int op_not(int num1) {
	return ~num1;
}

int op_xor(int num1, int num2) {
	return num1 ^ num2;
}

int op_rem(int num1, int num2) {
	return num1 % num2;
}

int op_inc(int num1) {
	return num1 + 1;
}

int op_dec(int num1) {
	return num1 - 1;
}

union operation *get_operands(char op, bool *is_one_op) {
	static union operation target;

	switch (op) {
	case '~':
		target.op_1.op_func = op_not;
		goto one_op;
	case 'i':
		target.op_1.op_func = op_inc;
		goto one_op;
	case 'd':
		target.op_1.op_func = op_dec;
		goto one_op;
	case '+':
		target.op_2.op_func = op_add;
		break;
	case '-':
		target.op_2.op_func = op_sub;
		break;
	case '*':
		target.op_2.op_func = op_mul;
		break;
	case '/':
		target.op_2.op_func = op_div;
		break;
	case '&':
		target.op_2.op_func = op_and;
		break;
	case '|':
		target.op_2.op_func = op_or;
		break;
	case '^':
		target.op_2.op_func = op_xor;
		break;
	case '%':
		target.op_2.op_func = op_rem;
		break;
	default:
		return NULL;
	}

	*is_one_op = false;
	printf("First number: ");
	scanf("%d", &target.op_2.operands[0]);

	printf("Second number: ");
	scanf("%d", &target.op_2.operands[1]);

	return &target;

one_op:
	*is_one_op = true;
	printf("Number: ");
	scanf("%d", &target.op_1.operand);
	return &target;
}

int main(void) {
	const union operation *t;
	int ans;
	char op;
	bool is_one_op;

input:
	printf("Available operations: +, -, *, /, &, |, ~, ^, %%, i (inc), d (dec)\n"
		"Enter an operation: ");
	scanf(" %c", &op);

	t = get_operands(op, &is_one_op);
	if (t == NULL) {
		printf("Invalid operation '%c'\n", op);
		goto input;
	}

	ans = is_one_op ? t->op_1.op_func(t->op_1.operand) : t->op_2.op_func(t->op_2.operands[0], t->op_2.operands[1]);
	printf(" = %d\n", ans);
	goto input;
}
