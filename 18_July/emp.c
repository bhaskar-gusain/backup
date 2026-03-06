#include "stdio.h"
#include "stdlib.h"


struct database
{
	char *name;
	int id;
	int git_role;
	char *bg;
	char *dep;


	struct database *next;


};




struct database *head = NULL;


void create()
{

	struct database *mem,*new_mem,*ptr,*dptr;
	
	mem = (struct database*)malloc(sizeof(struct database));

	ptr = (struct database*)malloc(sizeof(struct database));

	ptr = head;

	mem->name = malloc(sizeof(char));
	printf("Enter name\n");
	scanf("%s", mem->name);
	printf("Enter id\n");
	scanf("%d", &mem->id);
	printf("Enter role\n");
	scanf("%d", &mem->git_role);

	mem->bg = malloc(sizeof(char));
	printf("Enter blood group\n");
	scanf("%s", mem->bg);
	mem->dep = malloc(sizeof(char));
	printf("Enter department\n");
	scanf("%s", mem->dep);


	if(head == NULL)
	{

		head = mem;
		head->next = NULL;


	}

	else
	{

		while(ptr->next != NULL)
		{
			ptr = ptr->next;
		}

		ptr->next = mem;
	}
}



void display()
{

	struct database *ptr;

	ptr = head ;

	if(ptr == NULL){
		printf("Empty database\n");

	}

	else {

		while(ptr != NULL)
		{

			printf("%s\n", ptr->name);
			printf("%d\n", ptr->id);
			printf("%d\n", ptr->git_role);
			printf("%s\n", ptr->bg);
			printf("%s\n", ptr->dep);


			ptr = ptr->next;
		}
	}


}


void delete()
{

	struct database *ptr,*pre_ptr;

	ptr = head ;


	if(ptr == NULL){
		printf("Empty database\n");

	}

	else {

		int id;
		printf("Enter id to delete\n");
		scanf("%d",&id);


		if(ptr->id == id)
		{
			head = ptr->next;
		}


		else 
		{
			while(ptr != NULL && ptr->id != id){
				pre_ptr = ptr;
				ptr = ptr->next;
			}
			if(ptr == NULL)
			{
				printf("Invalid\n");
				return;
			}
			ptr = pre_ptr;
			ptr->next = ptr->next->next;


		}
	}




}

int main()
{
	int choice;
	
	while(1)
	{
		printf("choice\n");
		scanf("%d",&choice);

	switch (choice)
	{
		case 0: // add


			create();
			
			break;

		case 1: // remove

			delete();
			break;
		case 2: //display

			display();	

			break;

		default:
			printf("Invalid choice enter again\n");
			exit(0);
			break;

	}

	}
}
