#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


#define max 1000

int main(int argc, char *argv[])
{
	int l = 1000;
	FILE *fp , *fp2;
	char s[l];
	int filecmp(FILE *, FILE *);
	char *prog = argv[0]; /* program name for errors */
	if (argc == 1 ) /* no args; copy standard input */
		printf("...");
	else if(argc == 3){
		while (--argc > 0)
			if ((fp = fopen(*++argv, "r")) == NULL) {
				//fprintf(stderr, "%s: can't open %s\n",prog, *argv);
				exit(1);
			} 
			else if((fp2 = fopen(*++argv, "r")) == NULL){
				//fprintf(stderr, "%s: can't open %s\n",prog, *argv);
                                exit(1);
			}

			else{	
				filecmp(fp, fp2);	
				fclose(fp);
				fclose(fp2);
			}
	}
	if (ferror(stdout)) {
		fprintf(stderr, "%s: error writing stdout\n", prog);
		exit(2);
	}
	exit(0);
}


int filecmp(FILE *fp1, FILE *fp2)
{
	char s[max];
	char t[max];
	
	while( fgets(s,max,fp1) != NULL && fgets(t,max,fp2) != NULL){
		
		if(strcmp(s,t) != 0){

			printf("%s",s);
                        printf("%s",t);
		        return 0;	
		}
			
	}

	
	printf("same file");

	return 0;


}

