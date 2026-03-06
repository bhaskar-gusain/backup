#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <fcntl.h>


#define SOCKET_NAME "/tmp/temp.socket"
#define BUFFER_SIZE 100

int main(int argc, char *argv[])
{
	struct sockaddr_un addr;
	int ret;
	int data_socket;
	char buffer[BUFFER_SIZE];

	/* Create local socket. */

	data_socket = socket(AF_UNIX, SOCK_SEQPACKET, 0);
	if (data_socket == -1) {
		perror("socket");
		exit(EXIT_FAILURE);
	}


	memset(&addr, 0, sizeof(addr));

	/* Connect socket to socket address */

	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SOCKET_NAME, sizeof(addr.sun_path) - 1);

	ret = connect(data_socket, (const struct sockaddr *) &addr,sizeof(addr));
	if (ret == -1) {
		fprintf(stderr, "The server is down.\n");
		exit(EXIT_FAILURE);
	}

	/* Send arguments. */

	//---------------------------
	char buff[1000];
        int fd;
	fd = open("temp.txt",O_RDWR,S_IRWXU);
	ret = read(fd, &buff , 1000);
	//-------------------------------

	ret = write(data_socket , buff , 1000);
	if (ret == -1) {
		perror("write");
	}
	//printf("%s",buff);
	system("md5sum temp.txt");	
	system("md5sum temp.txt > /home/bhaskargusain/Desktop/final_eval/mdsum.txt");

	fd = open("mdsum.txt",O_RDWR,S_IRWXU);
	ret = read(fd, &buffer , 100);
	sprintf(buff,"%s %s","\nmd5sum = ",buffer);
	
	ret = write(data_socket , buff , 1000);
        if (ret == -1) {
                perror("write");
        }



	strcpy(buffer, "END");
	ret = write(data_socket, buffer, strlen(buffer) + 1);
	if (ret == -1) {
		perror("write");
		exit(EXIT_FAILURE);
	}


	/* Close socket. */

	close(data_socket);

	exit(EXIT_SUCCESS);
}

