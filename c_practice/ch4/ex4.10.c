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



int getop(char []);
void push(double);
double pop(void);
int mgetline(char [],int);


char t[MAXOP];

int main()
{
	int type , a=0;	
	double op2,op1;
	char op3;
	char s[MAXOP];	

	
	//mgetline(s,MAXOP);	

	while ((type = getop(s)) != EOF ) {
		switch (type) {
		case NUMBER:
			//printf("\ns = %s\n",s);
			push(atof(t));
			break;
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
		case SIN:
			push(sin(pop()));
			break;
		case COS:
                        push(cos(pop()));
                        break;
		case TAN:
                        push(tan(pop()));
                        break;
		case '=':
			pop();
			op1=pop();
			var[op3 - 'a'] = op1;
			break;
		case '\n':
			printf("\t%.8g\n", pop());
			break;
		default:
			if(type >= 'a' && type  <= 'z'){
				op3=type;
				push(var[type - 'a']);
			}			
			else
				printf("error: unknown command %s\n", s);
			break;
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


int mgetline(char s[],int lim)
{
    int i,c;

    for(i=0;i<lim-1 && (c=getchar())!=EOF && c!='\n';++i)
        s[i]=c;

    if(c=='\n')
        s[i++]=c;
	
    else if (c == EOF)
	    s[i++] = EOF;
    s[i]='\0';

    return i;
}
 

int first = 1;
int q = 0;

int getop(char s[])
{
 	int i=0;
	int c,d;

	if(s[q] == '\0' || first ==1 )
	{
		mgetline(s,MAXVAL);
		first=0;
		q=0;
	}
	
        while ( s[q] == ' ' || s[q] == '\t')
		q++;

       

        if (!isdigit(s[q]) && s[q] != '.' && s[q] != '-' && (!isalpha(s[q]))){
                q++;
		return s[q-1];
	}
	
	c=s[q];
	if(isalpha(s[q])){
                while (isalpha(t[i++] = s[q++]));
                t[i-1]='\0';

                if(strcmp(t,"sin")==0){
			q--;
                        return SIN;}
                else if(strcmp(t,"cos")==0){
			q--;
                        return COS;}
                else if(strcmp(t,"tan")==0){
			q--;
                        return TAN;}
                else{
			q--;
                        return c;}
        }
	
	if (isdigit(s[q]))
        {
                 while (isdigit(t[i++] = s[q++]));

		if (s[q-1] == '.' ){
                	while (isdigit(t[i++] = s[q++]));
		}

                 return NUMBER;
        }

	c=s[q];
	if(s[q] == '-'){
                 if(isdigit(s[++q])){
                         t[i++]=c;
                         while (isdigit(t[i++] = s[q++]));
			 if (s[q-1] == '.' ){
               		      while (isdigit(t[i++] = s[q++]));
			 }
			 return NUMBER;
                 }
                 else
                         return '-';
			 

        }


	if( s[q] == EOF )
		return EOF;

}


