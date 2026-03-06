#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

char escape(char [] , char []);
char rev_escape(char [], char[]);
int main() 
{
	char inp[100];
	char ans[100];

	for (int i = 0; i < 100; i++){
		inp[i] = 0;
		ans[i] = 0;
	}
	int c,i=0;
        while ((c = getchar()) != EOF){
	
              inp[i++]=c;
	
	}

	escape(ans,inp);

	return 0;
}



char escape(char s[],char t[])
{
	int c,i,j;
	for (i=0 , j=0 ; t[i] != '\0' ; i++, j++){
	
		switch (t[i]) {
			
			case '\t':
				s[j] = '\\';
				s[++j]='t';
				break;

			case '\n':
				s[j] = '\\';
				s[++j] = 'n';
				break;

			default:
				s[j]=t[i];
				break;
		}
	}
	printf("%s",s);
}



char rev_escape(char s[],char t[])
{
        int c,i,j;
        for (i=0 , j=0 ; t[i] != '\0' ; i++, j++){
                if (t[i]=='\\')
                {
                switch (t[++i]) {

                        case 't':
                                s[j] = '\t';
                                break;

                        case 'n':
                                s[j] = '\n';
                                break;

                }
                }

                else
                        s[j]=t[i];
        }
        printf("%s",s);
}

