#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

#define MAXLINE 1000
#define LNO 30


int main(int argc, char *argv[])
{
        FILE *fp;
        char *prog = argv[0];
        char line[MAXLINE];

	while (--argc > 0){
		int pg = 1;
		int lno = 1;


                if ((fp = fopen(*++argv, "r")) == NULL) {
                        fprintf(stderr, "%s: can't open %s\n",prog, *argv);
                        exit(1);
                }
                else{
			printf("------------------------------\n");
			printf("Title  -   %s\n" , *argv);
			printf("Page no - %d\n\n" , pg);

                        while( fgets(line,MAXLINE,fp) != NULL ){
					printf("%s", line);
					lno++;

					if(lno > LNO){
						pg++;
						printf("------------------------------\n");
						printf("Page no - %d\n\n" , pg);
						lno = 1;

					}

                         }
			fclose(fp);
			
                        }
                 }

}

