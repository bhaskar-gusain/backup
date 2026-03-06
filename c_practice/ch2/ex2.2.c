#include "stdio.h"
#include "stdlib.h"

int main ()
{

        int c,i;
        char s[100];
        int lim=100;
	for (i=0; i < lim-1 ; ++i)
        {
       	 	s[i]='\0';

        }


        for (i=0; i < lim-1 ; ++i)
        {
                c=getchar();
                if(c==EOF)
                        break;
                else if(c=='\n')
                        break;
                else
                        s[i]=c;

        }
	printf("%s",s);

        return 0;

}

