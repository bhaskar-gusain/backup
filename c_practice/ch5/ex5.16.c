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

int rev = 0 , fold = 0 , dir = 0;

int main(int argc, char *argv[])
{
	int nlines;
	
	int numeric = 0 ;

	if(argc > 1){
		if((*++argv)[0] == '-'){
			int a = strlen(*argv);

			for(int i = 1 ; i<a; i++)
			{
				switch((*argv)[i]){
					case 'n':
						numeric = 1;
						break;
					case 'r':
                                                rev = 1;
                                                break;
					case 'f':
                                                fold = 1;
                                                break;
				        case 'd':
                                                dir = 1;
                                                break;
					default:
						printf("invalid input");
						i = a;
						break;
				}	

			}
		}
		
	}

	if ((nlines = readlines(lineptr, MAXLINES)) >= 0) {
		qqsort((void**) lineptr, 0, nlines-1, (int (*)(void*,void*))(numeric ? numcmp : ((fold || dir) ? strcmpf : strcmp)));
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

	if(dir == 1){

	while(!isalnum(*s) && *s != '\0' && *s != ' '){
		s++;}
	while(!isalnum(*t) && *t != '\0' && *t != ' ' ){
                t++;}
	}

	if(fold == 1){
        for (; tolower(*s) == tolower(*t) ;  s++, t++)
        {
                if (*s == '\0')
                        return 0;
        }
        return (tolower(*s) - tolower(*t));
        }


	for (; *s == *t ;  s++, t++)
        {	
		if (*s == '\0')
                        return 0;
        }
        return *s - *t;

	
	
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
