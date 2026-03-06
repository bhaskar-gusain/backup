#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

int mgetline(char s[],int lim)
{
    int c,i;
    
    for(i=0;i<lim-1 && ((c=getchar())!=EOF) && c!='\n';++i)
        s[i]=c;

    if(c=='\n')
    {
        s[i]=c;
        ++i;
    }
    s[i]='\0';

    return i;
}


int strend(char *s, char *t)
{

        int len;
        len = strlen(t);

        while(*s != '\0')
                s++;
        s--;

        while(*t != '\0')
                t++;
        t--;

        while(len>0 && *t == *s)
        {

                t--;
                s--;
                len--;

        }
//      t++;
//      printf("%c\n",*t);
        if(len == 0)
                return 1;
        else
                return 0;
}
int main()
{
        char s[100];
        char p[100];
	
	mgetline(s,100);
	mgetline(p,100);


        printf("%d\n",strend(s,p));

        return 0;
}


