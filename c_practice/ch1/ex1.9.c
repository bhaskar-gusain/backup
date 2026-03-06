#include "stdio.h"
#include "stdlib.h"

int main()
{
	int c,n=0;
	while((c=getchar())!=EOF)
	{	
		while(c=='\t' ||  c==' ')
		{
			c=getchar();
			n=1;
		}
		if(n==1)
		{
			printf(" ");
			n=0;
		}
		putchar(c);
	
	}
        return 0;
}
                                                                                                                        
