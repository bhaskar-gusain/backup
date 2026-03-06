#include "stdio.h"
#include "stdlib.h"

#define MAXLINE 1000

int INDEX=0;

int getl(char [], int );
int func(char [],char []);
int del(char [],int);


int main()
{
        int len,count=0,vir;
        char line[MAXLINE];
        char all[MAXLINE];
	for (int i=0;i<1000;i++)
		all[i]='\0';
        while ((len = getl(line, MAXLINE)) > 0)
        {

                if(len==1 && line[0] == '\n');
			
                else
                        func(all,line);
        }

        printf("\n%s",all);
        return 0;
}

int getl(char s[],int lim)
{
        int c, i;
        for (i=0; i < lim-1 && (c=getchar())!=EOF && c!='\n'; ++i)
                s[i] = c;


        while(s[i-1] =='\t' || s[i-1] == ' ' )
        {
                s[i]='\0';
                --i;
        }

        if (c == '\n')
        {
                s[i] = c;
                ++i;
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
