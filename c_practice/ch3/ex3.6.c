#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

void itoa(int, char[], int);
void reverse(char[]);

int main()
{
	char s[100];

	itoa(255, s, 4);
	
	return 0;
}

void itoa(int n, char s[], int b)
{
	int i, sign;
	if ((sign = n) < 0) 
		n = -n;
	i = 0;
	do
	{
		s[i++] = n % 10 + '0'; 
	} while ((n /= 10) > 0);
	if (sign < 0)
		s[i++] = '-';
	s[i] = '\0';
	reverse(s);
	for (int j=0;j<b-i;j++)
		printf("%c",' ');
	printf("%s",s);
}

void reverse(char s[])
{
    int c,i,j;

    for(i=0,j=strlen(s)-1;i<j;i++,j--)
        c=s[i],s[i]=s[j],s[j]=c;
}


