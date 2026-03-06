#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <signal.h>
#include <sys/wait.h>
#include <pthread.h>

#include <malloc.h>
#include <sys/shm.h>
#include <sys/stat.h>

#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>


#include <sys/socket.h>
#include <sys/un.h>

pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;

void* f_read(void* arg)
{
	while(1){

		pthread_mutex_lock(&mut);

		FILE *fp = fopen("file.txt","r");
		if (fp == NULL) { 
			printf("File Not Found! read\n"); 
			return -1; 
		} 
		char buff[100];
		fread(buff, 1, sizeof(buff) - 1, fp);
		//printf("Reading - %s", buff);
		fclose(fp);

		pthread_mutex_unlock(&mut);
	}

}


void* f_write(void* arg)
{
	while(1)
	{
		pthread_mutex_lock(&mut);

		FILE *fp = fopen("file.txt","a");
		if (fp == NULL) { 
			printf("File Not Found! write\n"); 
			return -1; 
		} 
		fwrite((char*) arg, 1, sizeof(arg) - 1, fp);
		//printf("Writing\n");
		fclose(fp);
		pthread_mutex_unlock(&mut);

	}

}

void* monitor(void* arg1)
{
	while(1)
	{
		pthread_mutex_lock(&mut);



		FILE *fp = fopen("file.txt","r");
		char *file = "file.txt";
		if (fp == NULL) { 
			printf("File Not Found! monitor\n"); 
			return -1; 
		} 	
		fseek(fp, 0L, SEEK_END); 

		long int res = ftell(fp); 

		if(res > 10000){
			printf("File greater than 100bytes");
			remove(file);
			exit(1);

		}
		else
			printf("File size - %ld\n",res);
		pthread_mutex_unlock(&mut);

	}
	
}



int main()
{
	pthread_t *thread1;
	pthread_t *thread2;
	pthread_t *thread3;

	char str[] = "hello\n";	
	pthread_create(&thread1,NULL,f_write,str);
	pthread_create(&thread2,NULL,f_read,NULL);
	pthread_create(&thread3,NULL,monitor,NULL);

	pthread_join(thread1,NULL);
	pthread_join(thread2,NULL);
	pthread_join(thread3,NULL);
	pthread_mutex_destroy(&mut);

	return 0;

}
