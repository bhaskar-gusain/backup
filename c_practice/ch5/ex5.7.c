#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

#define MAXLINES 5000/* max #lines to be sorted */

char *lineptr[MAXLINES];/* pointers to text lines */
int readlines(char *lineptr[], int nlines);
void writelines(char *lineptr[], int nlines);
void qqsort(char *lineptr[], int left, int right);
/* sort input lines */

int mgetline(char s[],int lim)
{
    int c,i;

    for(i=0;i<lim-1 && ((c=getchar())!=EOF) && c!='\n';++i)
        s[i]=c;

    if(c=='\n')
    {
        s[i]=c;
        ++i;
    }
    s[i]='\0';

    return i;
}


int main()
{
	int nlines;
	/* number of input lines read */
	if ((nlines = readlines(lineptr, MAXLINES)) >= 0) {
		qqsort(lineptr, 0, nlines-1);
		writelines(lineptr, nlines);
		return 0;
	} 
	else {
		printf("error: input too big to sort\n");
		return 1;
	}
}
#define MAXLEN 1000 /* max length of any input line */
int mgetline(char *, int);


char empty[1000];



int readlines(char *lineptr[], int maxlines)
{
	int len, nlines;
	char line[MAXLEN];
	char *p = empty;
        	
	nlines = 0;
	while ((len = mgetline(line, MAXLEN)) > 0){
	if (nlines >= maxlines || (p+len) > (empty +1000))
		return -1;
	else {
	
	line[len-1] = '\0'; /* delete newline */
	strcpy(p, line);
	lineptr[nlines++] = p;
	p+=len;
	}
	}
	return nlines;
}
/* writelines: write output lines */
void writelines(char *lineptr[], int nlines)
{
	int i;
	for (i = 0; i < nlines; i++)
		printf("%s\n", lineptr[i]);
}

void qqsort(char *v[], int left, int right)
{
	int i, j;
	void swap(char *v[], int i, int j);
	if (left >= right) /* do nothing if array contains */
		return;
	/* fewer than two elements */
	for (i = left; i <= right; i++){
		for(j = i+1; j <=right ; j++ ){
			if (strcmp(v[i], v[j]) > 0)
				swap(v,i,j);
		}
	}
}

void swap(char *v[], int i, int j)
{
	char *temp;
	temp = v[i];
	v[i] = v[j];
	v[j] = temp;
}



