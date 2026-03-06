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


void writer (unsigned long ram, FILE* stream)
{
	//system("date");
	fprintf (stream, "%lu\n",ram);
	fflush (stream);
	sleep (1);

}

void reader (FILE* stream)
{
	char buffer[1024];
	while (!feof (stream) && !ferror (stream) && fgets (buffer, sizeof (buffer), stream) != NULL){
		system("date");
		fputs (buffer, stdout);}
}

int main()
{
	pid_t pid;
	int fds[2];
	int read_fd;
	int write_fd;
	pipe(fds);
	read_fd = fds[0];
	write_fd = fds[1];
	struct sysinfo info;
	unsigned long ram;

	pid = fork ();
	if (pid == (pid_t) 0) {
		FILE* stream;
		close (fds[1]);
		stream = fdopen (fds[0], "r");
		reader (stream);
		close (fds[0]);
	}
	else {
		FILE* stream;
		close (fds[0]);
		stream = fdopen (fds[1], "w");
		while(1)
		{
			if (sysinfo(&info) == 0) {  

				//printf("RAM ---- %lu\n",info.freeram);
				ram = info.freeram;

			} 
			else 
			{
				perror("sysinfo");
			}

			writer (ram, stream);
		}
		close (fds[1]);

	}

	return 0;
}

