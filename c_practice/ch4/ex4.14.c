#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


#define swap(t,x,y) {t z;\
        z=x;\
        x=y;\
        y=z;}



int main()
{
        char x,y;
        x='a';
        y='b';
        swap(char , x ,y);
        printf("x = %c , y = %c",x,y);
}

