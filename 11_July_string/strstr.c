#include "stdio.h"
#include "string.h"
#include "fcntl.h"
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>

int main()
{
	int fd,ret;
	char *usr;	// user string
	char *str;      // content of file
	char *ans;	// final truncated string

	int i =0;
	int j = 0;
	int k = 0;
	int flag = 0;
	int size;

	if((usr = malloc( sizeof(char))) == NULL) 
	{
		perror("malloc");
	}

	printf("Enter text\n");   //user string data
	scanf("%s",usr);

	fd = open ( "input.txt",  O_RDWR ,  S_IWUSR | S_IRUSR  );
	if(fd < 0){
		perror("open");
		exit(0);
	}

	size = lseek(fd,0,SEEK_END);  //to identify sizeof file 


	if((str = malloc(size * sizeof(char))) == NULL)              //memory allocation of str and ans
	{
		perror("malloc");
	}
	if((ans = malloc(size * sizeof(char))) == NULL)
	{
		perror("malloc");
	}


	lseek(fd,0,SEEK_SET);     //offset = 0 , starting of file

	ret = read (fd, str ,size );      //storing content of input.txt in str
	if(ret == -1 )
	{
		perror("read");
		exit(0);
	}


	//----------------strstr logic------------------------//
	

	for( ; i < size ;  i++)
	{
		if(str[i] == usr[0])
		{
			if(usr[1] == '\0')        //chararcter matching
			{
				flag = 1;

			}
			else{                   //string matching
				j = i;
				for(k = 1; k < strlen(usr); k++)
				{
					if(str[++j] == usr[k])
					{
						flag = 1;
					}
					else
						flag = 0;
				}
			}
		}

		if(flag == 1)
		{
			printf("\nFound\n");
			printf("Offset - %d\n",i);
			printf("\nString is - \n\n");
			j = 0;
			while(i < size)
			{
				ans[j++] = str[i++];

			}

			break;

		}

		else if (flag == 0 && i == (size - 1))
			printf("Not found\n");

	}

	//--------------------------------------------------------------//
	
	printf("%s",ans);             //truncated matched string
	
	free(str);									
	free(usr);
	free(ans);

	ret = close(fd);            //closing open file

	if(ret == -1){
		perror("close");
		exit(0);
	}
	return 0;
}
