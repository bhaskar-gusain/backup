#include "stdio.h"
#include "stdlib.h"

#define MAXLINE 1000

int INDEX=0;

int getl(char [], int );
int func(char [],char []);

int main()
{
        int len;
        char line[MAXLINE];
        char all[MAXLINE];
        while ((len = getl(line, MAXLINE)) > 0)
        if (len > 10)
        {
                func(all,line);
        }
        else
                all[INDEX]='\0';

        printf("\n%s",all);
        return 0;
}

int getl(char s[],int lim)
{
        int c, i;
        for (i=0; i < lim-1 && (c=getchar())!=EOF && c!='\n'; ++i)
                s[i] = c;
        if (c == '\n')
        {
                s[i] = c;
                ++i;
        }
        else
        {
                while((c=getchar())!=EOF && c!='\n')
                        ++i;
                if(c=='\n')
                {
                        s[i]=c;
                        ++i;
                }
        }

        s[i] = '\0';
        return i;
}

int func(char all[],char line[])
{
        int i=0;
        while ((all[INDEX] = line[i]) != '\0')
        {
                ++INDEX;
                ++i;
        }

}
