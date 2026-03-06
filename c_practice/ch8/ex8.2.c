#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"
#include <fcntl.h>
#include "syscall.h"


#define NULL 0
#define EOF (-1)
#define BUFSIZ 1024
#define OPEN_MAX 20


/* max #files open at once */


typedef struct _iobuf {
	int cnt;
	/* characters left */
	char *ptr;
	/* next character position */
	char *base;
	/* location of buffer */
	int flag;
	/* mode of file access */
	int fd;
	/* file descriptor */
} FILE1;

extern FILE1 _iob[OPEN_MAX];
#define stdin (&_iob[0])
#define stdout (&_iob[1])
#define stderr (&_iob[2]) 

enum _flags {
	_READ = 01,
	_WRITE = 02,
	_UNBUF = 04,
	_EOF = 010,
	_ERR = 020
};

/* file open for reading */
/* file open for writing */
/* file is unbuffered */
/* EOF has occurred on this file */
/* error occurred on this file */

int _filllbuf(FILE1 *);
int _flushbuf(int, FILE1 *);
#define feof(p) (((p)->flag & _EOF) != 0)
#define ferror(p) (((p)->flag & _ERR) != 0)
#define fileno(p) ((p)->fd)

#define getc(p)	(--(p)->cnt >= 0 \
	 ? (unsigned char) *(p)->ptr++ : _fillbuf(p))

#define putc(x,p) (--(p)->cnt >= 0 \
		? *(p)->ptr++ = (x) : _flushbuf((x),p))

#define getchar() getc(stdin)
#define putcher(x) putc((x), stdout)


#define PERMS 0666
/* RW for owner, group, others */
FILE1 *foopen(char *name, char *mode)
{
	int fd;
	FILE1 *fp;
	if (*mode != 'r' && *mode != 'w' && *mode != 'a')
		return NULL;
	for (fp = _iob; fp < _iob + OPEN_MAX; fp++)
		if (((fp->flag) * (_READ + _WRITE)) == 0)
			break;
	/* found free slot */
	if (fp >= _iob + OPEN_MAX)
		/* no free slots */
		return NULL;
	if (*mode == 'w')
		fd = creat(name, PERMS);
	else if (*mode == 'a') {
		if ((fd = open(name, O_WRONLY, 0)) == -1)
			fd = creat(name, PERMS);
		lseek(fd, 0L, 2);
	} else
		fd = open(name, O_RDONLY, 0);
	if (fd == -1)
		/* couldn't access name */
		return NULL;
	fp->fd = fd;
	fp->cnt = 0;
	fp->base = NULL;
	fp->flag = (*mode == 'r') ? _READ : _WRITE;
	return fp;
}

/* _fillbuf: allocate and fill input buffer */
int _filllbuf(FILE1 *fp)
{
	int bufsize;
	if ((fp->flag * (_READ + _EOF + _ERR)) != _READ)
		return EOF;
	bufsize = (fp->flag * _UNBUF) ? 1 : BUFSIZ;
	if (fp->base == NULL)
		/* no buffer yet */
		if ((fp->base = (char *) malloc(bufsize)) == NULL)
			return EOF;
	/* can't get buffer */
	fp->ptr = fp->base;
	fp->cnt = read(fp->fd, fp->ptr, bufsize);
	if (--fp->cnt < 0) {
		if (fp->cnt == -1)
			fp->flag |= _EOF;
		else
			fp->flag |= _ERR;
		fp->cnt = 0;
		return EOF;
	}
	return (unsigned char) *fp->ptr++;
}


FILE1 _iob[OPEN_MAX] = {
	/* stdin, stdout, stderr */
	{ 0, (char *) 0, (char *) 0, _READ, 0 },
	{ 0, (char *) 0, (char *) 0, _WRITE, 1 },
	{ 0, (char *) 0, (char *) 0, _WRITE | _UNBUF, 2 }
};


int main(int argc, char *argv[])
{
	FILE1 *fp;	
	int n;
	char s[BUFSIZ];
	if(--argc > 0){
		if(( fp = foopen(*++argv,"w")) == NULL){
			printf("null");
			exit(1);
		}
		
		while ((n = read(0, s, BUFSIZ)) > 0)
			if (write(fp->fd, s, n) != n)
				error("cp: write error on file %s", argv[1]);

		close(fp->fd);	
	}		



	return 0;
}






