#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

#define MAXLINE 1000

int gettline(char [], int) ;
int strindex(char [], char []);

char pattern[] = "hello";

int main()
{
	char line[MAXLINE];
	int found = 0;
	while (gettline(line, MAXLINE) > 0){
		if (strindex(line, pattern) >= 0)
		{
			//printf("%s", line);
			found=strindex(line,pattern);
		}
	}
	printf("%d",found);
}


int gettline(char s[], int lim)
{
	int c, i;
	i = 0;
	while (--lim > 0 && (c = getchar()) != EOF && c!='\n')
		s[i++] = c;
	if (s[i] == '\n' )
		s[i++]=c;;	
	s[i] = '\0';
	return i;
}


int strindex(char s[], char t[])
{
	int i, j, k,flag;
	for (i = 0; s[i] != '\0'; i++)
	{
		for (j = i, k = 0; t[k] != '\0' && s[j] == t[k]; j++, k++);

		if (k > 0 && t[k] == '\0')
			flag=1;
	}

	if (flag == 1)
		return i-strlen(t);
	else
		return -1;
}

