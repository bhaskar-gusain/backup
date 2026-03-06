#include "stdio.h"
#include "stdlib.h"

int add(int a,int b)
{
	return a+b;
}
int sub(int a,int b)
{
        return a-b;
}
int mul(int a,int b)
{
        return a*b;
}
int divi(int a,int b)
{
        return a/b;
}


int main()
{
	int choice,no1,no2;

	int (*ptr[4])(int,int);

	*ptr = add;
	*(ptr+1) = sub;
	*(ptr+2) = mul;
	*(ptr+3) = divi;

	printf("Enter no\n");
	scanf("%d %d",&no1,&no2);

	printf("What do you want to do?\n0: add\n1: sub\n2: mul\n3: div\n");
	scanf("%d",&choice);

	switch (choice)
	{
		case 0: 
			printf("%d",(*ptr)(no1,no2));
			break;

		case 1: 
			printf("%d",(*(ptr+1))(no1,no2));

			break;

		case 2: 
			printf("%d",(*(ptr+2))(no1,no2));

			break;

		case 3: 
			printf("%d",(*(ptr+3))(no1,no2));

			break;

		default:
			printf("Invalid choice enter again\n");
			break;

	}
}
