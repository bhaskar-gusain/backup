#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

#define SIZE 100

int getch(void);
void ungetch(int);

int getfloat(float *pn)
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

	i=0;

	for (*pn = 0.0; c != '\n' && c != EOF ;){
		
		if(isdigit(c)){
			*pn = 10.0 * (*pn) + (c - '0');
				c = getch();
		}
		else if( c == '.')
			while(isdigit(c = getchar())){
				i++;
			  	*pn = 10.0 * (*pn) + (c - '0');
			}
	}
	
	*pn *= sign;
	*pn *= (pow (10,-i));
	if (c != EOF)
		ungetch(c);
	return c;
}


int main()
{
	int n,s=0;
	float array[SIZE];
	for (n = 0; n < SIZE && (s = getfloat(&array[n])) != EOF; n++)
	{
		if(s)
        	        printf("%.6f",array[n]);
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


