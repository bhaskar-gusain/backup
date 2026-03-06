#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

#define MAXWORD 100

int getword(char *, int);

struct key {
	char *word;
	int count;
} keytab[] = {
	"auto", 0,
	"break", 0,
	"case", 0,
	"char", 0,
	"const", 0,
	"continue", 0,
	"default", 0,
	/* ... */
	"unsigned", 0,
	"void", 0,
	"volatile", 0,
	"while", 0
};

#define NKEYS (sizeof keytab / sizeof(keytab[0]))


char *keyword[NKEYS];
int keycount[NKEYS];

int biinsearch(char *word, struct key tab[], int n)
{
        int cond;
        int low, high, mid;
        low = 0;
        high = n - 1;
        while (low <= high) {
                mid = (low+high) / 2;
                if ((cond = strcmp(word, tab[mid].word)) < 0)
                        high = mid - 1;
                else if (cond > 0)
                        low = mid + 1;
                else
                        return mid;
        }
        return -1;
}



/* count C keywords */
int main()
{
	int n;
	char word[MAXWORD];
	while (getword(word, MAXWORD) != EOF)
		if (isalpha(word[0]))
			if ((n = biinsearch(word, keytab, NKEYS)) >= 0)
				keytab[n].count++;
	for (n = 0; n < NKEYS; n++)
		if (keytab[n].count > 0)
			printf("%4d %s\n",keytab[n].count, keytab[n].word);
	return 0;
}


int getword(char *word, int lim)
{
	int c,d, getch(void);
	void ungetch(int);
	char *w = word;

	while (isspace(c = getch()));

	if (c != EOF)
		*w++ = c;

	if (!isalpha(c)) {

		if(c == '#'){
			 for(c=getch(); c != '\n' ;){
                                if(c == EOF)
                                        return EOF;
                                c=getch();
                        }
		}
		
		if(c == '\"'){
			for(c=getch(); c != '\"' ;){
				if(c == EOF)
					return EOF;
				c=getch();
			}
		}
		if(c == '/'){

			if((c = getch()) == '/'){
                                for(c=getch(); c != '\n' ; ){
                                        if(c == EOF)
                                                return EOF;
                                        c=getch();
                                }
                        }
		
			
			else if(c == '*'){
			for(c=getch() , d = getch(); c != '*' || d != '/' ; c=getch(), d=getch()){
                                ungetch(d);
                        }
			
			}
		}
			
		*w = '\0';
		return c;
	}

	for ( ; --lim > 0; w++){
		if (!isalnum(*w = getch()) && *w != '_') {
			ungetch(*w);
			break;
		}
	}

	*w = '\0';
	return word[0];

}


#define BUFSIZE 100
char buf[BUFSIZE];
int bufp = 0;
/* buffer for ungetch */
/* next free position in buf */
int getch(void) /* get a (possibly pushed-back) character */
{
	return (bufp > 0) ? buf[--bufp] : getchar();
}
void ungetch(int c)
/* push character back on input */
{
	if (bufp >= BUFSIZE)
		printf("ungetch: too many characters\n");
	else
		buf[bufp++] = c;
}
