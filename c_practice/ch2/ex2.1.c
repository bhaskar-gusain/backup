#include "stdio.h"
#include "stdlib.h"
#include "math.h"
#include "limits.h"
#include "float.h"


/* inbuilt

int main()
{
        
        char a;
        short int b;
        int c;
        long d;

        printf("%ld\n",UINT_MAX);       
        printf("%ld\n",INT_MAX);
        printf("%ld\n",INT_MIN);
        printf("%ld\n",UINT_MAX);
        printf("%ld\n",UCHAR_MAX);
        printf("%ld\n",SCHAR_MAX);
        printf("%ld\n",SCHAR_MIN);


        
        return 0;
}
*/

long double size(long);

int main()
{

        long a;
        long ans;

        ans=sizeof(a);

        printf("Usingned long : %Ld\n",size(ans)-1);
        //printf("Signed char : %ld\n",size(ans)-1);
        //printf("Unsigned int : %ld\n",size(ans)-1);
        //printf("Signed int : %ld\n",size(ans)-1);
        //printf("Unsigned char :l %ld\n",size(ans)-1);
        //printf("Unsigned char : %ld\n",size(ans)-1);


        return 0;
}

long double size(long a)
{
        long x = 8 * a;
        long double ans;
        ans = pow(2,x);
}

