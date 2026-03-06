#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"


unsigned rightrot(int x, int n)
{
        int y,z;
        y = x >> n;
        z = x << (32-n);
        x = y | z;
        return x;



}
int main()
{
        int x = 0x25;
        printf("%x\n",rightrot(x,3));
        return 0;
}

