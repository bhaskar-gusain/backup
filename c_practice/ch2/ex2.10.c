#include "stdio.h"
#include "string.h"


int lower(int c)
{
	return ((c >= 'A' && c <= 'Z') ? (c + 'a' - 'A') : (c));
}

int main()
{
	
	int x = 'G';
	printf("%c\n",lower(x));

	return 0;
}

