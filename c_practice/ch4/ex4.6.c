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


int main()
{
	int type;	
	double op2,op1;
	char op3;
	char s[MAXOP];

	while ((type = getop(s)) != EOF) {
		switch (type) {
		case NUMBER:
			push(atof(s));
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
		/*case 's':
			sp=0;
			break;

		case 't':
			printf("\t%.8g\n",val[sp]);
		        break;*/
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
		//printf("%f",f);
		val[sp++] = f;
	}
	else
		printf("error: stack full, can't push %g\n", f);
}
	/* pop: pop and return top value from stack */
double pop(void)
{
	if (sp > 0)
		return val[--sp];
	else {
		printf("error: stack empty\n");
		return 0.0;
	}
}



int getch(void);
void ungetch(int);
/* getop: get next character or numeric operand */
int getop(char s[])
{
	int i,c,d;
	
	while ((s[0] = c = getch()) == ' ' || c == '\t');

	s[1] = '\0';
	
	if (!isdigit(c) && c != '.' && c != '-' && (!isalpha(c)))
		return c;
	
	i = 0;
	
	
	if(isalpha(c)){
		while (isalpha(s[++i] = c = getch()));
		s[i]='\0';	
		
		if(strcmp(s,"sin")==0){
			ungetch(c);
			return SIN;	
		}	
		else if(strcmp(s,"cos")==0){
			ungetch(c);
			return COS;
		}
		else if(strcmp(s,"tan")==0)
		{
			ungetch(c);
			return TAN;
		}
		else if(i == 1){
                        ungetch(c);
                        return s[0];
                }
	}


	if (isdigit(c))
        {
                 while (isdigit(s[++i] = c = getch()));

        }
        if(c == '-'){
                 if(isdigit(c=getch())){
                         s[++i]=c;
                         while (isdigit(s[++i] = c = getch()));
                 }
                 else{
                         ungetch(c);
			 return '-';
		 }
        }

	
	if (c == '.')
	/* collect fraction part */
		while (isdigit(s[++i] = c = getch()));
	
	s[i] = '\0';
	
	if (c != EOF)
		ungetch(c);
	
	return NUMBER;
}


#define BUFSIZE 100
char buf[BUFSIZE];
int bufp = 0;
/* buffer for ungetch */
/* next free position in buf */
int getch(void) /* get a (possibly pushed-back) character */
{
	return (bufp > 0) ? buf[--bufp] : getchar();
}
void ungetch(int c)
/* push character back on input */
{
	if (bufp >= BUFSIZE)
		printf("ungetch: too many characters\n");
	else
		buf[bufp++] = c;
}
