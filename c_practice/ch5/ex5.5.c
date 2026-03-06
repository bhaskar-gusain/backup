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


int strnncpy(char *s, char *t , int n)
{
        while(n>0)
        {
                *s++ = *t++;
                n--;
        }
}

void strnncat(char *s, char *t , int n)
{
        while ( *s++ != '\0'); /* find end of s */
        s--;

	while(n>0)
        {
                *s++ = *t++;
                n--;

        }

}

int strnncmp(char *s, char *t , int n)
{
	for (int i=1 ; *s == *t , i<n;  s++, t++, i++){
	if (*s == '\0')
		return 0;
	}
	return *s - *t;
}


int main()
{
        char s[100] = "hello";
        char p[100];
	int len;
	//mgetline(q,100);
	mgetline(p,100);
	scanf("%d",&len);
        //strnncpy(s,p,len);
	//strnncat(s,p,len);
	printf("%d",strnncmp(s,p,len));


        //printf("%s",s);

        return 0;
}

