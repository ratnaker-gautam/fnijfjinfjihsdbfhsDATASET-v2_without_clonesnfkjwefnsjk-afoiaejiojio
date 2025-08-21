//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define YEAR_MAX 999
#define MONTH_MAX 12
#define DAY_MAX 31

typedef struct Date
{
    int year;
    int month;
    int day;
} Date;

Date convert_string_to_date(char *str)
{
    Date date;

    char *year_str = strchr(str, '-');
    char *month_str = strchr(year_str, '-');
    char *day_str = strchr(month_str, '-');

    date.year = atoi(year_str) - 1000;
    date.month = atoi(month_str) - 1;
    date.day = atoi(day_str);

    return date;
}

char *convert_date_to_string(Date date)
{
    char *str = malloc(20);

    sprintf(str, "%d-%d-%d", date.year + 1000, date.month + 1, date.day);

    return str;
}

int main()
{
    char *str = "1066-01-01";
    Date date = convert_string_to_date(str);
    char *date_str = convert_date_to_string(date);

    printf("Date: %s", date_str);

    free(date_str);

    return 0;
}