#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

int any(char s[],char t[])
{
        int i,j;
        i=j=0;

        for(i=0;i<strlen(s);i++)
        {
                for(j=0;j<strlen(t);j++)
                {
                        if(s[i]==t[j])
                                return i;
                        else
                                return -1;
                }

        }


}


int main()
{
        char a[]="Bhaskargusain";
        char b[]="z";
        int x;

        x=any(a,b);
        printf("%d\n",x);
        return 0;
}

