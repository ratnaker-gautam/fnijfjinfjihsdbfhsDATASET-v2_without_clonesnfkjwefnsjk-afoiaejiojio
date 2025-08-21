//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MONTHS 12
#define DAYS_PER_MONTH 31
#define LEAP_YEAR (2000)

typedef struct {
    int day;
    int month;
    int year;
} Date;

void printDate(Date date) {
    printf("%d-%02d-%02d\n", date.year, date.month, date.day);
}

int isLeapYear(int year) {
    if (year % 4 == 0 && (year % 100!= 0 || year % 400 == 0)) {
        return 1;
    }
    return 0;
}

int parseDate(char *dateStr, Date *date) {
    char *token = strtok(dateStr, "-");
    if (token == NULL) {
        return 0;
    }
    date->year = atoi(token);

    token = strtok(NULL, "-");
    if (token == NULL) {
        return 0;
    }
    date->month = atoi(token);

    token = strtok(NULL, "-");
    if (token == NULL) {
        return 0;
    }
    date->day = atoi(token);

    if (date->month < 1 || date->month > MONTHS) {
        return 0;
    }

    if (date->day < 1 || date->day > DAYS_PER_MONTH) {
        return 0;
    }

    if (date->year <= 0) {
        return 0;
    }

    if (date->year > LEAP_YEAR && isLeapYear(date->year)) {
        return 0;
    }

    return 1;
}

int main() {
    char input[1024];
    Date date;

    printf("Enter a date in the format YYYY-MM-DD: ");
    fgets(input, sizeof(input), stdin);

    if (parseDate(input, &date)) {
        printDate(date);
    } else {
        printf("Invalid date format.\n");
    }

    return 0;
}