#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"


int binsearch(int x, int v[], int n)
{
        for(int i=0 ; i<n ; i++ )
        {
                if(v[i] == x)
                        return i;
        }
        return -1;
}

int main()
{
        int x[8] = {0,20,30,40,50,60,70,80};
        int val;
        scanf("%d",&val);
        printf("%d\n",binsearch(val,x,8));


        return 0;
}
