#include <stdio.h>

void main()
{
    float fahr, celsius;
    float lower, upper, step;
    lower = 0.0;
    upper = 300.0;
    step = 20.0;
 
    printf("----------------------------\n");
    printf("Celsius");
    printf("\t\tFahrenheit\n");

    celsius = lower;
    while (celsius <= upper)
    {
        fahr = ((9.0 / 5.0 )* celsius) + 32.0;
        printf("%4.2f\t\t%4.2f\n", celsius, fahr);
        celsius = celsius + step;
    }
    printf("----------------------------\n");
}
