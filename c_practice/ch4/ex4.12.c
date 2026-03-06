#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


char itoa(long n, char s[])
{
        static int i=0;

        if (n < 0){
                n = -n;
                s[i++] = '-';
        }

        if(n/10)
                itoa(n/10 , s);
        s[i++] = n % 10 + '0';
        s[i]='\0';


        //if(isdigit(s[0]))
        //      printf("%s",s);
}


int main()
{
        char y[100];
        long x;
        if(scanf("%ld",&x))
                itoa(x,y);
        else
                printf("invalid input");

        printf("%s",y);
        return 0;
}

