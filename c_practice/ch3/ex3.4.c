#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

void reverse(char* str)
{
    // if the string is empty
    if (!str) {
        return;
    }
    // pointer to start and end at the string
    int i = 0;
    int j = strlen(str) - 1;

    // reversing string
    while (i < j) {
        char c = str[i];
        str[i] = str[j];
        str[j] = c;
        i++;
        j--;
    }
}


char itoa(long n, char s[])
{
	long i, sign;
	if ((sign = n) < 0) /* record sign */
		n = -n;
	/* make n positive */
	i = 0;
	do {
		/* generate digits in reverse order */
		s[i++] = n % 10 + '0'; /* get next digit */
	} while ((n /= 10) > 0);
	/* delete it */
	if (sign < 0)
		s[i++] = '-';
	s[i] = '\0';
	
	reverse(s);
	
}


int main()
{
	long x;
	char y[100];

	if(scanf("%ld",&x))
                itoa(x,y);
        else
                printf("invalid input");

        printf("%s",y);


	return 0;
}

