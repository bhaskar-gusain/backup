#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

#define MAXLINE 1000

int mgetline(char *line, int max);

int main(int argc, char *argv[])
{
	FILE *fp;
	char *prog = argv[0];
	char line[MAXLINE];
	int found = 0;
	if (argc < 2)
		printf("Usage: find pattern\n");
	else if(argc == 2){
		while (mgetline(line, MAXLINE) > 0)
			if (strstr(line, argv[1]) != NULL) {
				printf("%s", line);
				found++;
			}
	}

	else if( argc == 3){
		if ((fp = fopen(argv[2], "r")) == NULL) {
			fprintf(stderr, "%s: can't open %s\n",prog, argv[2]);
			exit(1);
		}
		else{
			while( fgets(line,MAXLINE,fp) != NULL ){

				if (strstr(line, argv[1]) != NULL) {
					printf("%s", line);
					found++;
				}
			 }
		 }
		 fclose(fp);

	}
	return found;
}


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

