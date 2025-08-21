//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_DATE_LENGTH 64

typedef struct {
    int year;
    int month;
    int day;
} Date;

int is_valid_date(Date date) {
    if (date.month < 1 || date.month > 12) {
        return 0;
    }
    if (date.day < 1 || date.day > 31) {
        return 0;
    }
    if (date.month == 2) {
        if (date.day > 29) {
            return 0;
        }
    } else if (date.month == 4 || date.month == 6 || date.month == 9 || date.month == 11) {
        if (date.day > 30) {
            return 0;
        }
    }
    return 1;
}

int is_leap_year(int year) {
    if (year % 4 == 0) {
        if (year % 100 == 0) {
            if (year % 400 == 0) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}

int parse_date(char *date_string, Date *date) {
    char *token = strtok(date_string, " ");
    if (token == NULL) {
        return 0;
    }
    date->month = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    date->day = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    date->year = atoi(token);
    if (!is_valid_date(*date)) {
        return 0;
    }
    return 1;
}

char *format_date(Date date, char *buffer) {
    strftime(buffer, MAX_DATE_LENGTH, "%d %b %Y", gmtime(&date));
    return buffer;
}

int main() {
    char input[MAX_DATE_LENGTH];
    Date date;
    printf("Enter a date in the format DD/MM/YYYY: ");
    fgets(input, MAX_DATE_LENGTH, stdin);
    if (parse_date(input, &date)) {
        printf("Valid date: %s\n", format_date(date, input));
    } else {
        printf("Invalid date\n");
    }
    return 0;
}