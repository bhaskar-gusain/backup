#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"


unsigned getbits(unsigned x, int p, int n, unsigned y)
{
        //return (x >> (p+1-n)) & ~(~0 << n) | ((~0 >> n) & y) ;

	return ((~(~0 << n) & y) << (p-n+1)) | (~(((x >> (p-n+1)) & ~(~0<<n)) << (p-n+1)) & x) ;
}
int main()
{
        int x = 0x25;
        printf("%x\n",getbits(x,4,3,0x8));

        return 0;
}

