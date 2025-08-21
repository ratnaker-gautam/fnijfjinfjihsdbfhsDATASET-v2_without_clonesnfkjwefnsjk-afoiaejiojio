//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_DATE_LENGTH 100
#define DAYS_PER_MONTH 31
#define MONTHS_PER_YEAR 12

struct date {
    int day;
    int month;
    int year;
};

struct date parse_date(char *date_str) {
    struct date date = {0};
    char *token = strtok(date_str, " ");
    if (token == NULL) {
        printf("Invalid date format.\n");
        exit(1);
    }
    date.day = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid date format.\n");
        exit(1);
    }
    date.month = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid date format.\n");
        exit(1);
    }
    date.year = atoi(token);
    if (date.day > DAYS_PER_MONTH || date.month > MONTHS_PER_YEAR) {
        printf("Invalid date.\n");
        exit(1);
    }
    return date;
}

void print_date(struct date date) {
    printf("The date is: %d-%d-%d\n", date.day, date.month, date.year);
}

int main() {
    char date_str[MAX_DATE_LENGTH];
    printf("Enter a date in the format DD MM YYYY: ");
    fgets(date_str, MAX_DATE_LENGTH, stdin);
    struct date date = parse_date(date_str);
    print_date(date);
    return 0;
}