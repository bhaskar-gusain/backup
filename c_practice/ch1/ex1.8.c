#include "stdio.h"
#include "stdlib.h"

int main()
{

        long b=0,t=0,n=0;
        int c;
        while((c=getchar())!=EOF)
	{
		if(c==' ')
                        ++b;
		else if(c=='\t')
			++t;
		else if(c=='\n')
			++n;
	}

        printf("\nBlanks : %ld\n",b);
	printf("Tabs : %ld\n",t);
	printf("Newline : %ld\n",n);

        return 0;
}

