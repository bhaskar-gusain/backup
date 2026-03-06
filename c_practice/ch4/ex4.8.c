#include<stdio.h>
#include<string.h>

#define MAXBUF 100
#define MAXLINE 100

int bufp=0;
int buf;

int getch(void);
void ungetch(int c);

int main(void)
{
    int c;

    c = '*';
    ungetch(c);

    while((c=getch()) != EOF){

        putchar(c);
    }

    return 0;
}

void ungetch(int c)
{
    if(bufp != 0 ){
        printf("ungetch: too many characters\n");
    }
    else{
        buf = c;
        bufp = 1;

    }
}

int getch(void)
{
    if(bufp != 0)
    {
            bufp=0;
            return buf;
    }
    else
            getchar();
}

