#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"
#include "stdio.h"


void sttrcat(char *s, char *t)
{
        while ( *s++ != '\0'); /* find end of s */
	s--;
        while (*s++ = *t++);
}

int main()
{
        char s[100]="Hi hello dderer";
        char p[100]=" how are you";
        sttrcat(s,p);
        printf("%s",s);


        return 0;
}


