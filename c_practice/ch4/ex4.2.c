#include "stdio.h"
#include "stdlib.h"
#include "ctype.h"
#include "string.h"
#include "math.h"


double attof(char s[])
{
	double val, power, val1;
	int i, sign,powsign=1;
	for (i = 0; isspace(s[i]); i++) /* skip white space */
	;
	sign = (s[i] == '-') ? -1 : 1;
	if (s[i] == '+' || s[i] == '-')
		i++;
	for (val = 0.0; isdigit(s[i]); i++)
		val = 10.0 * val + (s[i] - '0');
	if (s[i] == '.')
		i++;
	for (power = 1.0; isdigit(s[i]); i++) {
		val = 10.0 * val + (s[i] - '0');
		power *= 10;
	}
	if(s[i]=='e' || s[i]=='E')
	{
		i++;
	}
	if(s[i]=='-' || s[i] == '+')
	{
		powsign = (s[i] == '-') ? -1 : 1;
		i++;
	}
	for(val1=0; isdigit(s[i]); i++)
	{
                val1 = 10.0 * val1 + (s[i] - '0');
	}
	return (sign * val / power) * (pow(10,(powsign*val1)));
}

int main()
{
	
	int i;
	char s[]="12.33e-11";
	
	printf("%g\n",attof(s));
	
	return 0;
}



