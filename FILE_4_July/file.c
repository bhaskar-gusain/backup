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
	
	int choice = 0;
	char str[100];
	int fd=0;
	int ret=0;

	while(1){
		printf("What do you want to do?\n1: create\n2: write\n3: read\n4: append\n5: quit\n");
		scanf("%d",&choice);
		
		switch (choice)
		{
			case 1: //create
				printf("Enter text file name you want to create\n");
				scanf("%s",str);
				fd = open(str,  O_CREAT,  S_IWUSR| S_IRUSR  );
				ret = close(fd);	
				if(ret == -1){
					perror("close");
					exit(0);
				}
				break;

			case 2: //write
				printf("Enter text file name you want to write in\n");
				scanf("%s",str);

				fd = open ( str,  O_RDWR | O_TRUNC ,  S_IWUSR| S_IRUSR  );
				if(fd < 0){
					perror("open");
					exit(0);
				}
				
				printf("Enter text\n");
				
				scanf("%s",str);
				
				ret = write (fd,&str,strlen(str));
				
				if(ret == -1 )
				{
					perror("write");
					exit(0);
				}
				
				ret = close(fd);
				
				if(ret == -1){
					perror("close");
					exit(0);
				}

				break;

			case 3: //read
				printf("Enter text file name you want to read\n");
                                scanf("%s",str);

                                fd = open (str, O_RDONLY , S_IRUSR  );
                                if(fd < 0){
                                        perror("open");
                                        exit(0);
                                }
                                
                                ret = read (fd,str,sizeof(str));
                                if(ret == -1 )
                                {
                                        perror("write");
                                        exit(0);
                                }

				printf("Content of file - \n%s",str);
				
				printf("\n");
				ret = close(fd);

				if(ret == -1){
					perror("close");
					exit(0);
				}

				break;

			case 4: //append

				printf("Enter text file name you want to write in\n");
				scanf("%s",str);

				fd = open (str ,  O_RDWR | O_APPEND  ,  S_IWUSR  );
				if(fd < 0){
					perror("open");
					exit(0);
				}

				printf("Enter text\n");

				scanf("%s",str);

				ret = write (fd,str,strlen(str));

				if(ret == -1 )
				{
					perror("write");
					exit(0);
				}

				ret = close(fd);

				if(ret == -1){
					perror("close");
					exit(0);
				}

				break;

			case 5: //exit
				printf("Thank you\n");
				exit(0);
				break;

			default: 
				printf("Invalid choice enter again\n");
				break;
		}
	}

	return 0;
}

