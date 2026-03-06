#include "stdio.h"
#include "string.h"
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>


pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;


struct node{

	int id;
	char name[20];
	float value;

	struct node *prev;
	struct node *next;

};

struct node *head0;
struct node *head1;   //head0 - temp          head1 - hum

void *add_val()        //temp
{
	pthread_mutex_lock(&mut);
	

	struct node *ptr =(struct node*) malloc(sizeof(struct node));
	
	struct node *tmp = head0;

	ptr->id = 1;

	strcpy(ptr->name,"temp");
	ptr->value = random()%100;

	if(head0 == NULL) //first data
	{	
		head0 = ptr;
		head0->prev = NULL;
		head0->next = NULL;


	}

	else
	{	
		while(tmp->next != NULL){
			tmp = tmp->next;
		}

		tmp->next = ptr;
		ptr->next = NULL;
		ptr->prev = tmp;
	}

	printf("id - %d\t|",ptr->id);
	printf("name - %s\t|",ptr->name);
	printf("Temperature value updated - %f\n",ptr->value);
	
	pthread_mutex_unlock(&mut);
}

void *add_val2()     //humid
{
        pthread_mutex_lock(&mut);


        struct node *ptr =(struct node*) malloc(sizeof(struct node));

        struct node *tmp = head1;

        
	ptr->id = 2;

	strcpy(ptr->name,"humid");
	ptr->value = random()%100;


        if(head1 == NULL) //first data
        {
                head1 = ptr;
                head1->prev = NULL;
                head1->next = NULL;


        }

        else
        {
                while(tmp->next != NULL){
                        tmp = tmp->next;
                }

                tmp->next = ptr;
                ptr->next = NULL;
                ptr->prev = tmp;
        }

	printf("id - %d\t|",ptr->id);
	printf("name - %s\t|",ptr->name);
	printf("Humidity value updated - %f\n",ptr->value);


        pthread_mutex_unlock(&mut);
}


void undo(int id)
{

	struct node *tmp;
	if(id == 1)
		tmp = head0;

	else if(id ==2)
		tmp = head1;

	else{
		printf("wrong input\n");
		return;
	}

	if(tmp == NULL) //first data
	{
		printf("Empty\n");

		return;
	}

	else
	{
		while(tmp->next != NULL){
			tmp = tmp->next;
		}
		if(tmp->prev == NULL)
		{
			printf("No previous value\n");
			return;
		}

		tmp = tmp->prev;
		tmp->next = NULL;

		printf("value - %f\n",tmp->value);


	}

}

int main()
{
	pthread_t thread1;
	pthread_t thread2;   //thread1 - temp , thread2 - humidity
	int choice,id;
	while(1){
		printf("Enter choice\n1- data enter\n2- undo\n3- exit\n");
		scanf("%d",&choice);

		switch (choice){

			case 1:
				pthread_create(&thread1,NULL,&add_val,NULL);
				pthread_create(&thread2,NULL,&add_val2,NULL);

				pthread_join(thread1,NULL);
				pthread_join(thread2,NULL);

				break;
			case 2:
				printf("Enter id\n");
				scanf("%d",&id);

				undo(id);
				break;
			case 3:
				free(head0);
				free(head1);
				exit(0);
				break;
			default:
				printf("wrong input\n");
		}
	}
	
	pthread_mutex_destroy(&mut);	
	return 0;
}
