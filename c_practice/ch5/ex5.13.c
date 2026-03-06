#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

#define MAXLINE 1000

char *lineptr[MAXLINE];

int mgetline(char s[],int lim)
{
    int i,c;

    for(i=0;i<lim-1 && (c=getchar())!=EOF && c!='\n';++i)
        s[i]=c;

    if(c=='\n')
        s[i++]=c;

    s[i]='\0';

    return i;
}



char empty[1000];

int readlines(char *lineptr[], int maxlines)
{
	int len, nlines;
	char line[MAXLINE];
	char *p = empty;

	nlines = 0;
	while ((len = mgetline(line, MAXLINE)) > 0){
	if (nlines >= maxlines || (p+len) > (empty +1000))
		return -1;
	else {

	line[len-1] = '\0'; 
	strcpy(p, line);
	lineptr[nlines++] = p;
	p+=len;
	}
	}
	return nlines;
}

int main(int argc, char *argv[])
{	
	char line[MAXLINE];

	int nlines;
	int c = 0 , d = 0;
	int j = 0 , i=0;

	nlines = readlines(lineptr, MAXLINE);
   
	if(argc == 1){
		if (nlines<=10)
		{
                for(j = 0; j < nlines ; j++)
                        printf("%s\n", lineptr[j]);
		}
		
		else{
			for(j = nlines - 9 ; j < nlines ; j++)
                        	printf("%s\n", lineptr[j-1]);
		}

	}

	else if(argc == 2 && ((*++argv)[0]) == '-'){
		
				

		(*argv)[0] = ' '; 
		c = atof(*argv);

		if(isdigit(*++argv[0])){
		
		for(j = nlines - c + 1; j <= nlines ; j++)
                        printf("%s\n", lineptr[j-1]);
		}

		else
			printf("Invaid input");

	}


}
