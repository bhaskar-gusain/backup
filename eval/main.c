#include <stdio.h>

void stoh(const char*);

int main() {
	char input[256];

	printf("Enter a string: ");
	fgets(input, sizeof(input), stdin);

	printf("Hexadecimal representation:\n");
	stoh(input);

	return 0;
}

