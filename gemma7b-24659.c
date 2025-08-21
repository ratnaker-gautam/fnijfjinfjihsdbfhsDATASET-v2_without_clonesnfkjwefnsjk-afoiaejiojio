//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: high level of detail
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

int main() {
    char date_str[MAX_DATE_LEN];
    Date date;

    printf("Enter the date in the format YYYY-MM-DD: ");
    scanf("%s", date_str);

    if (validate_date(date_str, &date) == 0) {
        printf("Invalid date format.\n");
    } else {
        print_date(date);
    }

    return 0;
}

int validate_date(char *date_str, Date *date) {
    char *year_str, *month_str, *day_str;
    int year, month, day;

    if (strlen(date_str) != MAX_DATE_LEN) {
        return -1;
    }

    year_str = strtok(date_str, "-");
    month_str = strtok(NULL, "-");
    day_str = strtok(NULL, "-");

    year = atoi(year_str);
    month = atoi(month_str);
    day = atoi(day_str);

    if (year < 1 || year > 2000) {
        return -1;
    }

    if (month < 1 || month > 12) {
        return -1;
    }

    if (day < 1 || day > 31) {
        return -1;
    }

    date->year = year;
    date->month = month;
    date->day = day;

    return 0;
}

void print_date(Date date) {
    printf("The date is: %d-%d-%d\n", date.year, date.month, date.day);
}