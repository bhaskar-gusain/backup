#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


static int j;

void reverse(char str[])
{
        //j = strlen(str) - 1;
        static int i = 0;
        int c=0;

        c = str[i];
        str[i] = str[j];
        str[j] = c;

        j--;
        i++;
        if(i<j)
                reverse(str);
}


int main()
{
        char s[100];
        int c,q=0;

        while((c=getchar()) != '\n')
                s[q++]=c;

        s[q]='\0';


        j = strlen(s) -1 ;

        reverse(s);

        printf("%s",s);


        return 0;
}

