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
#include <sys/sysinfo.h>


#include <sys/socket.h>
#include <sys/un.h>

#include <sys/ipc.h>
#include <sys/sem.h>
#include <mqueue.h>

#define SIZE 100

int main(int argc,char *argv[])
{
	mqd_t msgq;	
	char buff[SIZE];

	memset(buff, 0, SIZE);	
	printf("Enter msg to be sent to reciever %s\n", argv[1]);
	scanf("%s", buff);	
	if ((msgq = mq_open (argv[1], O_WRONLY | O_CREAT, 0666, NULL)) == -1) {
		perror ("Server: mq_open (server)");
		exit (1);
	}
	

	if (mq_send(msgq, buff , strlen(buff) + 1,0) == -1 )
	{
		perror ("Client: Not able to send message to server");
		exit (1);
	}
	if(mq_close(msgq))
	{
		perror("closing");
		exit(1);
	}


	return 0;
}
