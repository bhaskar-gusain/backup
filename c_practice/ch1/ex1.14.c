#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include <stdbool.h>



void main()
{
        int c,flag=0,wc=0,state=1;
        int ndigit[10],character[26];
        for (int i = 0; i < 10; ++i)
                ndigit[i] = 0;
        for (int i = 0; i < 26; ++i)
                character[i] = 0;


        while ((c = getchar()) != EOF)
        {

                if (c >= '0' && c <= '9')
                        ++ndigit[c-'0'];
                else if(c>='a' && c<='z')
                        ++character[c-'a'];
                else if(c>='A' && c<='Z')
                        ++character[c-'A'];

        }

        char v = 'a';
     
        for(int i =0;i<26;i++)
        {
                printf("%c\t",v);
                v++;
                for(int j =0;j<character[i];j++)
                {
                        printf("*");
                }
                printf("\n");

        }
}  
