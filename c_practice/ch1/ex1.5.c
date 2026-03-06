#include <stdio.h>

#define lower 0.0
#define upper 300.0
#define step 20.0

void main()
{
    float fahr,celsius;
    printf("----------------------------\n");
    printf("Celsius");
    printf("\t\tFahrenheit\n");

    for(celsius=upper;celsius>=0;celsius=celsius-step)
    {
        printf("%.2f\t\t%.2f\n",celsius,((9.0 / 5.0 )* celsius) + 32.0);
    }
    printf("----------------------------\n");
}
