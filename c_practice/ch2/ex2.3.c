#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

int htoi(char s[])
{
	int i,n=0;
	for(i = 0; i<strlen(s); i++)
	{
		if(isdigit(s[i]))
			n= (n*16) + (s[i] - '0');
		else if(s[i]>='a' && s[i]<= 'f')
			n= (n*16) + (s[i] - 'W' );
		else if(s[i]>='A' && s[i]<= 'F')
			n= (n*16) + (s[i] - '7' );
		else
			printf("Invalid");		
	}
	return n;

}


int main()
{
	char x[]="g";
	int y;
	

	y = htoi(x);
	printf("%d\n",y);

	return 0;
}

