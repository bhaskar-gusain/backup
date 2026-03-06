#include <ctype.h>
#include <stdio.h>

void stoh(const char *str) {
	while (*str) {
		printf("%x",*str);
		str++;
	}
	printf("\n");
}

