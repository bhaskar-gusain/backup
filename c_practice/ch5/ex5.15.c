#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


#define MAXLINES 5000
#define MAXLEN 5000
#define ALLOCSIZE 10000


char *lineptr[MAXLINES];
int readlines(char *lineptr[], int nlines);
void writelines(char *lineptr[], int nlines);
void qqsort(void *lineptr[], int left, int right, int (*comp)(void *, void *));
int numcmp(char *, char *);
int strcmpf(char *, char *);

int rev =0;

int main(int argc, char *argv[])
{
	int nlines;
	
	int numeric = 0 , fold = 0;


	if (argc > 1 && (strcmp(argv[1], "-n") == 0 || strcmp(argv[1], "-nr") == 0 ))
		numeric = 1;
	if (argc > 1 && (strcmp(argv[1], "-r") == 0 || strcmp(argv[1], "-nr") == 0 || strcmp(argv[1], "-rf") == 0))
                rev = 1;
	if (argc > 1 && (strcmp(argv[1], "-f") == 0 || strcmp(argv[1], "-rf") == 0))
		fold = 1;

	if ((nlines = readlines(lineptr, MAXLINES)) >= 0) {
		qqsort((void**) lineptr, 0, nlines-1, (int (*)(void*,void*))(numeric ? numcmp : (fold ? strcmpf : strcmp)));
		writelines(lineptr, nlines);
		return 0;
	} 

	
	else {
		printf("input too big to sort\n");
		return 1;
	}
}
int numcmp(char *s1, char *s2)
{
        double v1, v2;
        v1 = atof(s1);
        v2 = atof(s2);

        if (v1 < v2)
                return -1;
        else if (v1 > v2)
                return 1;
        else
                return 0;

}

int strcmpf(char *s, char *t)
{

        for (; tolower(*s) == tolower(*t) ;  s++, t++)
	{
		if (*s == '\0')
			return 0;
        }
        return (tolower(*s) - tolower(*t));
}


void swap(void *v[],int i, int j)
{
        void *temp;
        temp = v[i];
        v[i] = v[j];
        v[j] = temp;
}


void qqsort(void *v[], int left, int right, int (*comp)(void *, void *))
{
	int i, last;
	void swap(void *v[], int, int);
	if (left >= right)
		return;

      	
	swap(v, left, (left + right)/2);
	last = left;
	for (i = left+1 ; i <= right ; i++){
		if(rev == 0){
			if ((*comp)(v[i], v[left]) < 0)
				swap(v, ++last, i);
		}

		else
		{
			if ((*comp)(v[i], v[left]) > 0)
                        	swap(v, ++last, i);
		}

	}
	
	swap(v, left, last);
	qqsort(v, left, last-1, comp );
	qqsort(v, last+1, right, comp );
}

char *lineptr[MAXLINES];

static char allocbuf[ALLOCSIZE]; /* storage for alloc */
static char *allocp = allocbuf; /* next free position */
char *alloc(int n)
/* return pointer to n characters */
{
	if (allocbuf + ALLOCSIZE - allocp >= n) { /* it fits */
	allocp += n;
	return allocp - n; /* old p */
	} 
	else
		return 0;
}


int mgetline(char s[],int lim)
{
    int i,c;

    for(i=0;i<lim-1 && (c=getchar())!=EOF && c!='\n';++i)
        s[i]= c;

    if(c=='\n')
        s[i++]=c;

    s[i]='\0';

    return i;
}

void writelines(char *lineptr[], int nlines)
{
	while (nlines-- > 0)
	printf("%s\n", *lineptr++);
}

int readlines(char *lineptr[], int maxlines)
{
	int len, nlines;
	char *p, line[MAXLEN];
	nlines = 0;
	while ((len = mgetline(line, MAXLEN)) > 0){
	if (nlines >= maxlines || (p = alloc(len)) == NULL)
		return -1;
	else {
		line[len-1] = '\0'; /* delete newline */
		strcpy(p, line);
		lineptr[nlines++] = p;
	}
	}
	return nlines;
}
