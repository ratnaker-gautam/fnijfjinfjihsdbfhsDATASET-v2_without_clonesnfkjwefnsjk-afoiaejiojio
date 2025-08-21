//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATE_LENGTH 50
#define MAX_MONTH_NAME_LENGTH 20

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char* name;
    int length;
} Month;

Month months[12] = {
    {"January", 31},
    {"February", 28},
    {"March", 31},
    {"April", 30},
    {"May", 31},
    {"June", 30},
    {"July", 31},
    {"August", 31},
    {"September", 30},
    {"October", 31},
    {"November", 30},
    {"December", 31}
};

char* weekday_names[7] = {
    "Sunday",
    "Monday",
    "Tuesday",
    "Wednesday",
    "Thursday",
    "Friday",
    "Saturday"
};

char* get_month_name(int month) {
    return months[month].name;
}

int get_month_length(int month) {
    return months[month].length;
}

int is_leap_year(int year) {
    return (year % 4 == 0 && year % 100!= 0) || year % 400 == 0;
}

void print_date(Date date) {
    printf("%s, %d %s %d\n", weekday_names[date.day % 7], date.day, get_month_name(date.month), date.year);
}

int main() {
    char input[MAX_DATE_LENGTH];
    char* token;
    int day, month, year;
    Date date;

    printf("Enter a date in MM/DD/YYYY format: ");
    fgets(input, MAX_DATE_LENGTH, stdin);

    token = strtok(input, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        return 1;
    }

    day = atoi(token);
    if (day < 1 || day > 31) {
        printf("Invalid day.\n");
        return 1;
    }

    token = strtok(NULL, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        return 1;
    }

    month = atoi(token) - 1;
    if (month < 0 || month > 11) {
        printf("Invalid month.\n");
        return 1;
    }

    token = strtok(NULL, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        return 1;
    }

    year = atoi(token);
    if (year < 1000 || year > 9999) {
        printf("Invalid year.\n");
        return 1;
    }

    date.day = day;
    date.month = month;
    date.year = year;

    if (!is_leap_year(date.year)) {
        if (date.month == 2) {
            if (date.day > get_month_length(date.month)) {
                printf("Invalid day for non-leap year.\n");
                return 1;
            }
        }
    } else {
        if (date.month == 2) {
            if (date.day > 29) {
                printf("Invalid day for leap year.\n");
                return 1;
            }
        }
    }

    printf("The date %s is %s.\n", input, weekday_names[date.day % 7]);

    return 0;
}