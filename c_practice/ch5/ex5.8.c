#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "math.h"
#include "time.h"


static char daytab[2][13] = {
	{0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
	{0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
};
/* day_of_year: set day of year from month & day */
int day_of_year(int year, int month, int day)
{
	int i, leap;
	leap = year%4 == 0 && year%100 != 0 || year%400 == 0;

	if(month <= 12 && day <= daytab[leap][month]){

		for (i = 1; i < month; i++){
			day += daytab[leap][i];}
	}
	else{
		printf("error");
		return 0;}
	
	return day;
}

/* month_day: set month, day from day of year */
int month_day(int year, int yearday, int *pmonth, int *pday)
{
	int i, leap;
	leap = year%4 == 0 && year%100 != 0 || year%400 == 0;
	
	if((leap && yearday >366) || (!leap && yearday>365))
                return 0;
      	
	for (i = 1; yearday > daytab[leap][i] && yearday<367; i++)
    		yearday -= daytab[leap][i];

	
        *pmonth = i;
        *pday = yearday;
	
	
}


int main()
{
	//int a;	
	//if(a = day_of_year(2010,12,31))
	//	printf("day = %d\n",a);
	
	
	int m;
	int d;

	if(month_day(2010,366,&m,&d))
		printf("month = %d\nday = %d\n",m,d);
	else
		printf("error");

}
