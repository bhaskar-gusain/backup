#include "stdio.h"
#include "stdlib.h"

#define MAXLINE 1000


int getl(char [], int );
int reverse(char [],char [], int);



int main()
{
        int len,count=0,vir;
        char line[MAXLINE];
        char all[MAXLINE];
	for (int i=0;i<1000;i++)
                all[i]='\0';

        while ((len = getl(line, MAXLINE)) > 0)
        {
                reverse(all,line,len); 
		printf("%s",all);

        }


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

        s[i] = '\0';

        return i;
}

int reverse(char all[],char line[],int len)
{
        int i=0;
        while ((all[i] = line[len-i-2]) != '\0')
        {
		//if (all[i]=='\n')
		//	all[i]=' ';	
		++i;
        }

}

