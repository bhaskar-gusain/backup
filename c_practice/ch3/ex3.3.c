#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

char expand (char [] , char []);

int main() 
{
	char inp[1000];
	char ans[1000];

	for (int i = 0; i < 100; i++){
		inp[i] = 0;
		ans[i] = 0;
	}
	int c,i=0;
        while ((c = getchar()) != EOF)
	{
		inp[i++]=c;
	}

	expand(inp,ans);

	return 0;
}



char expand(char s1[],char s2[])
{
	int i,j;
	for( i=0,j=0 ; i < strlen(s1) ; i++ , j++)
	{
		
		if(s1[i] == '-' && s1[i-1] < s1[i+1]  && i>0) 
		{
			
			for(++s1[i-1]; s1[i-1]<s1[i+1]  ; ){
			
				s2[j++] = s1[i-1];
				++s1[i-1];
				
			}
			++i;
		}

		s2[j]=s1[i];
	}

	printf("%s",s2);

}

