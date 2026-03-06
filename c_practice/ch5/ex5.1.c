#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

#define SIZE 100

int getch(void);
void ungetch(int);


int getint(int *pn)
{
	int c, sign , i=0;
	while (isspace(c = getch()));

	while (!isdigit(c) && c != EOF && c != '+' && c != '-' && c != '\n') {
		c=getch();
		i++;
	}
	if(i)
		return 0;
	
	sign = (c == '-') ? -1 : 1;

	if (c == '+' || c == '-'){
		c = getch();
		if(!isdigit(c)){
			while(c != '\n'){
			c=getch();
			}
			return 0;
		}


	}

	
	for (*pn = 0; isdigit(c); c = getch())
		*pn = 10 * (*pn) + (c - '0');
	
	*pn *= sign;

	if (c != EOF)
		ungetch(c);
	return c;
}


int main()
{
	int n, s ,array[SIZE], getint(int *);
	
	for (n = 0; n < SIZE && (s = getint(&array[n])) != EOF; n++)
	{
		
		if(s)
        	        printf("%d",array[n]);
	        else{
                	
			printf("Not a valid no.");
		}

		printf("\n");

	}
	return 0;
}


#define BUFSIZE 100
char buf[BUFSIZE];
int bufp = 0;

int getch(void) /* get a (possibly pushed-back) character */
{
        return (bufp > 0) ? buf[--bufp] : getchar();
}

void ungetch(int c)
{
        if (bufp >= BUFSIZE)
                printf("ungetch: too many characters\n");
        else
                buf[bufp++] = c;
}


