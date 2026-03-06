#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

char itob(int , char [], int);
void reverse(char []);

int main()
{
	char s[100];

	itob(35,s,36);

	return 0;
}

char itob(int n,char s[],int b)
{
	int i=0;
	if (b>1){
	do {
			if((n%b)>=10)
			{
				s[i++] = (n % b) + 'A' - 10 ;	
			}
			else
			{
				s[i++] = (n % b) + '0';	
			}		
			
	} while ((n /= b) > 0);
	}
	else
		printf("Wrong base");
	s[i]='\0';
	reverse(s);
	printf("%s\n",s);   
}

void reverse(char s[])
{
    int c,i,j;

    for(i=0,j=strlen(s)-1;i<j;i++,j--)
        c=s[i],s[i]=s[j],s[j]=c;
}

