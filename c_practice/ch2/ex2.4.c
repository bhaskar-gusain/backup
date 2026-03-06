#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

char squeeze(char s[],char t[])
{
        int i,j;
        i=j=0;

        for(i=0;i<strlen(s);i++)
        {
                for(j=0;j<strlen(t);j++)
                {
                        if(s[i]==t[j])
                                s[i]='\n';
                }

        }

        for(i=0;i<strlen(s);i++)
        {
                if(s[i]=='\n');
                else
                        printf("%c",s[i]);
        }


}


int main()
{
        char a[]="Bhaskar gusain hi hello";
        char b[]="gusain";

        squeeze(a,b);
        return 0;
}
