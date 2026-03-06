#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


#include <stdarg.h>

void minprintf(char *fmt, ...)
{
	va_list ap; 
	char *p, *sval;
	int ival;
	double dval;
	void *pval;
	long lval;
	char cval;

	va_start(ap, fmt); 
	for (p = fmt; *p; p++) {
		if (*p != '%') {
			putchar(*p);
			continue;
		}
		switch (*++p) {
			case 'd':
				ival = va_arg(ap, int);
				printf("%d", ival);
				break;
			case 'f':
				dval = va_arg(ap, double);
				printf("%f", dval);
				break;
			case 'e':
			case 'E':
                                dval = va_arg(ap, double);
                                printf("%e", dval);
                                break;

			case 's':
				for (sval = va_arg(ap, char *); *sval; sval++)
					putchar(*sval);
				break;
			case 'p':
                                pval = va_arg(ap, void *);
                                printf("%p", pval);
                                break;
			case 'l':
                                lval = va_arg(ap, long);
                                printf("%ld", lval);
                                break;
			case 'c':
                                cval = va_arg(ap, char *);
                                printf("%c", cval);
                                break;
			case 'o':
			case 'O':
                                ival = va_arg(ap, int);
                                printf("%o", ival);
                                break;
			case 'x':
                        case 'X':
                                ival = va_arg(ap, int);
                                printf("%x", ival);
                                break;


			default:
				putchar(*p);
				break;
		}
	}
	va_end(ap); 

}
	
int main() 
{
	char str[100] = "vrushti";
	int a =10 ;
	float b =100.12;
	long x = 1087;
	char i = 'd';
	int *ptr=&a;
	int o = 012;


	//printf("%p\n",ptr);
	minprintf("%x",a);
	
	return 0;

}
