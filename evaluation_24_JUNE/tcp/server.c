#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_NAME "/tmp/temp.socket"
#define BUFFER_SIZE 1000

int main(int argc, char *argv[])
{
	struct sockaddr_un name;
	int down_flag = 0;
	int ret;
	int connection_socket;
	int data_socket;
	int result;
	char buffer[BUFFER_SIZE];

	/* Create local socket. */

	connection_socket = socket(AF_UNIX, SOCK_SEQPACKET, 0);
	if (connection_socket == -1) {
		perror("socket");
		exit(EXIT_FAILURE);
	}


	memset(&name, 0, sizeof(name));

	/* Bind socket to socket name. */

	name.sun_family = AF_UNIX;
	strncpy(name.sun_path, SOCKET_NAME, sizeof(name.sun_path) - 1);

	ret = bind(connection_socket, (const struct sockaddr *) &name,sizeof(name));
	if (ret == -1) {
		perror("bind");
		exit(EXIT_FAILURE);
	}

	ret = listen(connection_socket, 5);
	if (ret == -1) {
		perror("listen");
		exit(EXIT_FAILURE);
	}

	/* This is the main loop for handling connections. */

	for (;;) {

		/* Wait for incoming connection. */

		data_socket = accept(connection_socket, NULL, NULL);
		if (data_socket == -1) {
			perror("accept");
			exit(EXIT_FAILURE);
		}

		for (;;) {

			/* Wait for next data packet. */

			ret = read(data_socket, buffer, 1000);
			if (ret == -1) {
				perror("read");
				exit(EXIT_FAILURE);
			}


			/* Ensure buffer is 0-terminated. */

			printf("%s",buffer);

			/* Handle commands. */

			
			if (!strncmp(buffer, "DOWN", sizeof(buffer))) {
				down_flag = 1;
				break;
			}

			if (!strncmp(buffer, "END", sizeof(buffer))) {
				break;
			}


			
		}
		
		/* Close socket. */
		close(data_socket);

		/* Quit on DOWN command. */

		if (down_flag) {
			break;
		}
	}

	close(connection_socket);

	/* Unlink the socket. */

	unlink(SOCKET_NAME);

	exit(EXIT_SUCCESS);
}

