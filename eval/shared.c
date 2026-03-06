//Shared Memory between two processes, one will write data and another will read data
//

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


union semun {
	int val;
	struct semid_ds *buf;
	unsigned short int *array;
	struct seminfo *__buf;
};

int binary_semaphore_allocation (key_t key, int sem_flags)
{
	return semget (key, 1, sem_flags);
}

int binary_semaphore_deallocate (int semid)
{
	union semun ignored_argument;
	return semctl (semid, 1, IPC_RMID, ignored_argument);
}

int binary_semaphore_initialize (int semid)
{
	union semun argument;
	unsigned short values[1];
	values[0] = 1;
	argument.array = values;
	return semctl (semid, 0, SETALL, argument);
}

int binary_semaphore_wait (int semid)
{
	struct sembuf operations[1];
	operations[0].sem_num = 0;
	operations[0].sem_op = -1;
	operations[0].sem_flg = SEM_UNDO;
	return semop (semid, operations, 1);
}

int binary_semaphore_post (int semid)
{
	struct sembuf operations[1];
	operations[0].sem_num = 0;
	operations[0].sem_op = 1;
	operations[0].sem_flg = SEM_UNDO;
	return semop (semid, operations, 1);
}



int main()
{

	int semid = binary_semaphore_allocation(IPC_PRIVATE, IPC_CREAT | 0666);
	if (semid == -1) {
		perror("semget");
		exit(EXIT_FAILURE);
	}

	if (binary_semaphore_initialize(semid) == -1) {
		perror("semctl - initialization");
		exit(EXIT_FAILURE);
	}

        printf("Semaphore created and initialized successfully.\n");

	struct shmid_ds shmbuffer;
	int segment_id;
	char* shared_memory;
	int segment_size;
	const int shared_segment_size = 0x6400;

	segment_id = shmget (IPC_PRIVATE, shared_segment_size , IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
	shared_memory = (char*) shmat (segment_id, NULL, 0);
	printf ("shared memory attached at address %p\n", shared_memory);
	shmctl (segment_id, IPC_STAT, &shmbuffer);
	segment_size = shmbuffer.shm_segsz;
	printf ("segment size: %d\n", segment_size);

	pid_t child;

	child = fork();

	 if (child == -1) {
                perror("fork");
                exit(EXIT_FAILURE);
        }


	if(child != 0)
	{
		printf("Parent process creating shm\n");
		binary_semaphore_wait(semid);
		printf("Semaphore occupied by parent\n");
		sprintf (shared_memory,"%s","Hello, worazf esf ds fvgfeafegfd d.");
		binary_semaphore_post(semid);
		printf("Semaphore released by parent\n");
		wait(NULL);




	}	

	else if(child == 0 ){
		printf("Child Process Reading data\n");
		binary_semaphore_wait(semid);
		printf("Semaphore occupied by child\n");
		if(shared_memory != NULL){
			printf ("%s\n", shared_memory);
			shmdt (shared_memory);
			shmctl (segment_id, IPC_RMID, 0);
		}
		else
			printf("Empty shared_memory\n");		
		binary_semaphore_post(semid);
		printf("Semaphore released by child\n");
		exit(EXIT_SUCCESS);


	}

	if (binary_semaphore_deallocate(semid) == -1) {
		perror("semctl - deallocate");
		exit(EXIT_FAILURE);
	}

	printf("Semaphore deallocated successfully.\n");


	return 0;
}
