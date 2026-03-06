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

int entab(char s[])
{
	int i,j, p,q;
	int n; 
	int count = 0;
	int charac = 0;
	char t[100];

	for(i = 0 ; s[i] != '\0';i++)
	{	
		n = 0;
		count = 0;
		p = 0;
		q = 0;
		charac =0;


		if(s[i] == ' ')
		{		
			j=i;
			
			while(isalnum(s[--j])){
				charac++;
			}

			if (charac >= 8)
				charac %= 8;

			while(s[i++] == ' ')
				count++;

			count = count + charac;

			if(count == 8)
				printf("%c",'\t');

			else if(count > 8){
				n = count/8 ; //tab
				p = count%8 ; //space

				while(n-- > 0)
					printf("%c",'\t');
				while( p-- > 0)
					printf("%c",'+');
				}

			else if(count < 8){
				while(count-- > 0)
					printf("%c",'+');
			}
			i=i-2;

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
	
	entab(s);

	return 0;
}


