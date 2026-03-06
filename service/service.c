#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

void start_process() {
	pid_t pid = fork();
	int status;
	if (pid < 0) {
		perror("Fork failed");
		exit(EXIT_FAILURE);
	}

	if (pid == 0) { 
		execl("script.sh","script.sh", NULL);
		perror("execl failed");
		exit(EXIT_FAILURE);
	}

	waitpid(pid, &status, 0);
}

void handle_signal(int sig) {
	printf("Received signal %d, restarting process\n", sig);
	start_process();
}

int main() {
	signal(SIGTERM, handle_signal);
	signal(SIGINT, handle_signal);

	while (1) {
		start_process();
		sleep(1); 
	}

	return 0;
}

