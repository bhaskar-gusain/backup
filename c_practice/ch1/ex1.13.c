#include "stdio.h"
#include "stlib.h"


int hist(int arr[10])
{

        for(int i=0;i<10;i++)
        {
                printf("%d\t",i);
                for(int j=0;j<arr[i];j++)
                {
                        printf("%c",'*');
                }
                printf("\n");
        }

}



void main()
{
        int c,flag=0,wc=0,state=1;
        int ndigit[10];
        for (int i = 0; i < 10; ++i)
                ndigit[i] = 0;
        while ((c = getchar()) != EOF)
        {

                if (c >= '0' && c <= '9')
                        ++ndigit[c-'0'];

                else if(c==' ' || c=='\t' || c=='\n')
                {
                        if(flag==1)
                        {
                                printf("\t");
                                for(int i=0;i<wc;i++)
                                {
                                        printf("*");
                                }
                                printf("\n");
                                state=1;
                                wc=0;

                        }
                        flag=0;

                }
                else if(state == 1 )
                {
                        ++wc;
                        flag=1;
                        putchar(c);
                }
        }
        printf("\n-----HISTOGRAM------\n");

        hist(ndigit);
}


