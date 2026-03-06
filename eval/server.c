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

/* Read text from the socket and print it out. Continue until the
   socket closes. Return nonzero if the client sent a “quit”
   message, zero otherwise. */
int server (int client_socket)
{
	FILE *fp = fopen("file.txt", "a");
	if (!fp) {
		perror("fopen");
		return EXIT_FAILURE;
	}


	while (1) {


		int length;
		char* text;
		/* First, read the length of the text message from the socket.
		   read returns zero, the client closed the connection. */
		if (read (client_socket, &length, sizeof (length)) == 0)
			return 0;
		/* Allocate a buffer to hold the text. */
		text = (char*) malloc (length);
		/* Read the text itself, and print it. */
		read (client_socket, text, length);
		printf ("%s\n", text);

		if (!strcmp (text, "hi"))
			printf ("hello\n");
		
		fwrite(text, 1, sizeof(text) - 1 , fp);
		fclose(fp);
		/* Free the buffer. */
		
		if (!strcmp (text, "exit"));
		
		free (text);

	}
}
int main (int argc, char* const argv[])
{
	const char* const socket_name = argv[1];
	int socket_fd;
	struct sockaddr_un name;
	int client_sent_quit_message;
	/* Create the socket. */
	socket_fd = socket (PF_LOCAL, SOCK_STREAM, 0);
	/* Indicate that this is a server. */
	name.sun_family = AF_LOCAL;
	strcpy (name.sun_path, socket_name);
	bind (socket_fd, &name, SUN_LEN (&name));
	/* Listen for connections. */
	listen (socket_fd, 5);
	do {
		struct sockaddr_un client_name;
		socklen_t client_name_len;
		int client_socket_fd;
		/* Accept a connection. */
		client_socket_fd = accept (socket_fd, &client_name, &client_name_len);
		/* Handle the connection. */
		client_sent_quit_message = server (client_socket_fd);
		/* Close our end of the connection. */
		close (client_socket_fd);
	}
	while (!client_sent_quit_message);
	close (socket_fd);
	unlink (socket_name);
	return 0;
}
