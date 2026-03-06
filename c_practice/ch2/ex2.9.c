#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"

int bitcount(unsigned x)
{
	
	int b=0;
	while(x!=0)
	{
		b++;
		x &= (x-1);
	}
	
	
//	for(b=0; x!=0; x &= x-1)
  //      	++b;

	return b;



}
int main()
{
        int x = -66;
        printf("%d\n",bitcount(x));
        return 0;
}

