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
#include <errno.h>


#define MAX_MESSAGES 10
#define MAX_MSG_SIZE 1024
#define QUEUE_PERMISSIONS 0660

int main(int argc, char **argv) {
	if (argc <= 1) {
		printf("Provide a recipient msgQ name: format </msgq-name>\n");
		return 0;
	}

	struct mq_attr attr = {0};  
	attr.mq_flags = 0;
	attr.mq_maxmsg = MAX_MESSAGES;
	attr.mq_msgsize = MAX_MSG_SIZE;
	attr.mq_curmsgs = 0;

	mqd_t msgq_fd;
	if ((msgq_fd = mq_open(argv[1], O_RDONLY | O_CREAT, QUEUE_PERMISSIONS, &attr)) == -1) {
		perror("mq_open");
		exit(1);
	}

	struct mq_attr actual_attr;
	if (mq_getattr(msgq_fd, &actual_attr) == -1) {
		perror("mq_getattr");
		exit(1);
	}

	printf("Queue attributes: maxmsg=%ld, msgsize=%ld, curmsgs=%ld\n",actual_attr.mq_maxmsg, actual_attr.mq_msgsize, actual_attr.mq_curmsgs);

	char *buffer = malloc(actual_attr.mq_msgsize);
	if (!buffer) {
		perror("malloc");
		exit(1);
	}

	printf("Waiting for messages...\n");
	while (1) {
		memset(buffer, 0, actual_attr.mq_msgsize);
		if (mq_receive(msgq_fd, buffer, actual_attr.mq_msgsize, NULL) == -1) {
			perror("mq_receive");
			exit(1);
		}
		printf("Msg received from Queue: %s\n", buffer);
	}

	free(buffer);
	mq_close(msgq_fd);
	mq_unlink(argv[1]);
	return 0;
}
