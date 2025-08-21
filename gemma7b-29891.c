//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATE_LEN 20

typedef struct Date {
    int year;
    int month;
    int day;
} Date;

Date parse_date(char *date_str) {
    Date date;
    char *year_str, *month_str, *day_str;
    int year, month, day;

    year_str = strchr(date_str, '-') ? strchr(date_str, '-') + 1 : date_str;
    month_str = strchr(year_str, '-') ? strchr(year_str, '-') + 1 : year_str;
    day_str = strchr(month_str, '-') ? strchr(month_str, '-') + 1 : month_str;

    year = atoi(year_str);
    month = atoi(month_str);
    day = atoi(day_str);

    date.year = year;
    date.month = month;
    date.day = day;

    return date;
}

char *format_date(Date date) {
    char *formatted_date = malloc(MAX_DATE_LEN);
    snprintf(formatted_date, MAX_DATE_LEN, "%d-%d-%d", date.year, date.month, date.day);

    return formatted_date;
}

int main() {
    char *date_str = "2023-04-01";
    Date date = parse_date(date_str);
    char *formatted_date = format_date(date);

    printf("Parsed date: %s\n", formatted_date);

    free(formatted_date);

    return 0;
}