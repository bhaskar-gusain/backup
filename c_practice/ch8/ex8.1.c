#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"
#include "syscall.h"
#include <fcntl.h>
#include <stdarg.h>

#define PERMS 0666

void error(char * , ...);


/* cp: copy f1 to f2 */

int main(int argc, char *argv[])
{
	int f1, n;
	char buf[BUFSIZ];

	if (argc < 3)
		error("Usage: cp from to");
	while(--argc > 0){

		if ((f1 = open(*++argv, O_RDONLY, 0)) == -1)
			error("cp: can't open %s", *++argv);

		while ((n = read(f1, buf, BUFSIZ)) > 0)
			if (write(1, buf, n) != n)
				error("cp: write error on file %s", argv[1]);
	}
	close(f1);

	return 0;
}

void error(char *fmt, ...)
{
	va_list args;
	va_start(args, fmt);
	fprintf(stderr, "error: ");
	fprintf(stderr, fmt, args);
	fprintf(stderr, "\n");
	va_end(args);
	exit(1);
}
