#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


int main(int argc, char *argv[]) 
{
	int c;

	if (argc > 1)
	{
		if (strcmp(*++argv, "u" ) == 0)
		{
		   while ((c = getchar()) != EOF)
	                putchar(toupper(c));
		}

		else if(strcmp(*argv, "l" ) == 0){
		    while ((c = getchar()) != EOF)
                	putchar(tolower(c));
		}
		else
			printf("wrong input");
		
	}

	return 0;
}
