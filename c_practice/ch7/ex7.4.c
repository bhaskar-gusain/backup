#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"
#include <stdarg.h>

void minscanf(char *fmt, ...)
{
	va_list ap;
	char *p, *sval;
	int *ival , c;
	float *fval;
	long *lval;
        char *cval;
	double *dval;

	va_start(ap, fmt);
	for (p = fmt; *p; p++)
	{
		if (*p != '%')
		{
			putchar(*p);
			continue;
		}
		switch (*++p)
		{
		case 'd':
			ival = va_arg(ap, void *);
			scanf("%d", ival);
			break;
		case 'f':
			fval = va_arg(ap, void *);
			scanf("%f", fval);
			break;
		case 'e':
		case 'E':
			fval = va_arg(ap, void *);
			scanf("%g", fval);
			break;
		case 's':
			sval = va_arg(ap, void *);
			while(((*sval++) = getchar()) != '\n' && *sval != EOF);
			*sval = '\0';
			break;
		case 'l':
			lval = va_arg(ap, void *);
			scanf("%ld", lval);
			break;
		case 'c':
			cval = va_arg(ap, void *);
			scanf("%c", cval);
			break;
		case 'o':
		case 'O':
			ival = va_arg(ap, void *);
			scanf("%o", ival);
			break;
		case 'x':
		case 'X':
			ival = va_arg(ap, void *);
			scanf("%x", ival);
			break;
		default : 
			putchar(*p);
			break;
		}
	}
	va_end(ap);
}

int main()
{

	int a;
	int b;
	char ans[100];

	minscanf("%s", ans);

	printf("%s", ans);

	return 0;
}

