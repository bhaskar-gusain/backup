#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"

#define MAXOP 100
#define NUMBER '0'
#define MAXVAL 100

#define SIN '1'
#define COS '2'
#define TAN '3'


int sp = 0;
double val[MAXVAL];

int var[26];



void push(double);
double pop(void);


char t[MAXOP];

int main()
{
	int type , a=0;	
	double op2,op1;
	char op3;
	int ind;
	int t;
	char s[MAXOP];	

	while(scanf("%s",s) != EOF)
	{
		if( sscanf(s,"%lf",&op1) == 1)
			push(op1);

		else if( strlen(s) == 1 && sscanf(s,"%c",&op3) == 1)
		{
			type = op3;
			

			switch (type) {
				case '+':
					push(pop() + pop());
					break;
				case '*':
					push(pop() * pop());
					break;
				case '-':
					op2 = pop();
					push(pop() - op2);
					break;
				case '/':
					op2 = pop();
					if (op2 != 0.0)
						push(pop() / op2);
					else
						printf("error: zero divisor\n");
					break;
				case '%':
					op2=pop();
					op1=pop();
					if( op2 <= 0.0)
						printf("error neg no.\n");
					else
						push((int)op1%(int)op2);
					break;
				case '?':
					op2=pop();
					op1=pop();
					push(op2);
					push(op1);
					break;
					
				case '=':
					pop();
					op1=pop();
					var[ind - 'a'] = op1;
					break;

				case 'R':
					printf("\t%.8g\n", pop());
					break;
				default:

					if(type >= 'a' && type <= 'z'){

						ind = type;
						push(var[type - 'a']);
					}                       
					else
						printf("error: unknown command %s\n", s);  
					break;
			}
		}

		else if(strlen(s) == 3){
			
			if( strcmp(s,"sin") == 0)
				push(sin(pop()));

			else if(strcmp(s,"cos") == 0)
				push(cos(pop()));

			else if(strcmp(s,"tan") == 0)
				push(tan(pop()));
	
		}


	}

	return 0;
}


void push(double f)
{
	if (sp < MAXVAL){
		//printf("\npush = %f\n",f);
		val[sp++] = f;
	}
	else
		printf("error: stack full, can't push %g\n", f);
}

double pop(void)
{
	if (sp > 0)
		return val[--sp];
	else {
		printf("error: stack empty\n");
		return 0.0;
	}
}



