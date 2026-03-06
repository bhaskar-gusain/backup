#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"


unsigned invert(unsigned x, int p, int n)
{
        //return ;
        char y ,z;

        y = ((~x>>(p-n+1)) & ~(~0<<n)) << (p-n+1);

        z= ~(((x>>(p-n+1)) & ~(~0<<n)) << (p-n+1)) & x;

        x = z | y;

        return x;



}
int main()
{
        int x = 0x25;
        printf("%x\n",invert(x,3,2));
        //printf("%d\n",~(~0<<3) );
        return 0;
}

