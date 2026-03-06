#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <pthread.h>
#include <errno.h>
#include <ctype.h>


char vehicle[10];
char what[10];


struct status
{
	int count;
	struct status * next;
};

void enqueue_car();
void dequeue_car();

void enqueue_bike();
void dequeue_bike();

void enqueue_cycle();
void dequeue_cycle();


struct status *member_car = NULL;
struct status *member_bike = NULL;
struct status *member_cycle = NULL;

void *master_thread_fun()
{
	
	
	printf("Enter vehicle\n");
	scanf("%s",vehicle);
	printf("What do you want to do?(occupy or free)\n");
	scanf("%s",what);


	if(strcmp(vehicle,"car") == 0)
	{
		if(strcmp(what,"occupy") == 0){

			enqueue_car();
		}
		else
			dequeue_car();
	}

	else if(strcmp(vehicle,"bike") == 0)
        {
                if(strcmp(what,"occupy") == 0){

                        enqueue_bike();
                }
                else
                        dequeue_bike();
        }
	
	else if(strcmp(vehicle,"cycle") == 0)
        {
                if(strcmp(what,"occupy") == 0){

                        enqueue_cycle();
                }
                else
                        dequeue_cycle();
        }

	else
	{
		printf("Wrong vehicle\n");
		exit;
	}




}

int main()
{

	member_car = (struct status*) malloc (sizeof(struct status));
	member_bike = (struct status*) malloc (sizeof(struct status));
	member_cycle = (struct status*) malloc (sizeof(struct status));

	pthread_t thread;


	while(1){
	pthread_create(&thread,NULL,&master_thread_fun,NULL);
	

	pthread_join(thread,NULL);
	}

	return 0;
}


void enqueue_car()
{
        if(member_car->count >= 2)
        {
                printf("No space available\n");
                return;
        }
        else
        {
                printf("space available\n");
                (member_car->count)++;
                printf("space left is = %d\n",  2 - member_car->count);
                return;
        }

}


void dequeue_car()
{
        if(member_car->count <= 2  && member_car->count != 0)
        {
                (member_car->count)--;
                printf("space left is = %d\n", 2 - member_car->count);

                return;
        }
        else
        {
                printf("Error : No vehicle in parking\n");
        }

}


void enqueue_bike()
{
	if(member_bike->count >= 2)
	{
		printf("No space available\n");
		return;
	}
	else
	{
		printf("space available\n");
		(member_bike->count)++;
		printf("space left is = %d\n",  2 - member_bike->count);
		return;
	}


}


void dequeue_bike()
{
	if(member_bike->count <= 2  && member_bike->count != 0)
	{
		(member_bike->count)--;
		printf("space left is = %d\n", 2 - member_bike->count);

		return;
	}
	else
	{
		printf("Error : No vehicle in parking\n");
	}

}

void enqueue_cycle()
{

	if(member_cycle->count >= 2)
	{
		printf("No space available\n");
		return;
	}
	else
	{
		printf("space available\n");
		(member_cycle->count)++;
		printf("space left is = %d\n",  2 - member_cycle->count);
		return;
	}

}


void dequeue_cycle()
{
	if(member_cycle->count <= 2  && member_cycle->count != 0)
	{
		(member_cycle->count)--;
		printf("space left is = %d\n", 2 - member_cycle->count);

		return;
	}
	else
	{
		printf("Error : No vehicle in parking\n");
	}

}

