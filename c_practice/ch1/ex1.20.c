#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"
#include <fcntl.h>
#include "syscall.h"

int mgetline(char s[],int lim)
{
	int c,i;
	i=0;

	while((c = getchar()) != EOF && --lim > 0)
		s[i++] = c;
  		
	s[i] = '\0';

}

int detab(char s[])
{
	int i = 0 , j;
	int n = 8;
	int count = 0;
	for(i = 0 ; s[i] != '\0'; i++)
	{	
		j=i;
		n = 8;
		count = 0;
		if(s[i] == '\t')
		{
			if(i == 0 || s[i-1] == '\t' ){
				while(n-- > 0)
					printf("%c",' ');
			}

			else{
				while(isalnum(s[--j]))
					count++;
	
				n = 8-count;
				if(n == 0)
					n = 8;

				while( n--  > 0)
					printf("%c",' ');
			
			}
		}

		else
			printf("%c",s[i]);
	}


}

int main()
{
	int lim = 100;
char s[lim];
	mgetline(s,lim);
	
	detab(s);

	//printf("%s",s);

	return 0;
}


