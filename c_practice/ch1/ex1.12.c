#include "stdio.h"
#include "stdlib.h"



void main()
{
        int c,flag=0;

        while((c=getchar())!=EOF)
        {
                if(c == ' ' || c == '\t' || c=='\n')
                {
                        if(flag==1)
                        {
                                printf("\n");
                                flag = 0;
                        }
                }
                else
                {
                        putchar(c);
                        flag = 1;
                }


        }


}
