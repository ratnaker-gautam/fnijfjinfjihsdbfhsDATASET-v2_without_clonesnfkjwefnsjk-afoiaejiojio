//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STR_LEN 1024

typedef struct Date {
    int year;
    int month;
    int day;
} Date;

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int days_in_month(int year, int month) {
    switch (month) {
        case 2:
            return is_leap_year(year) ? 29 : 28;
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        default:
            return 31;
    }
}

Date parse_date(char *str) {
    Date date;
    char *p;

    p = strtok(str, "-/");

    if (p == NULL) {
        return (Date){0, 0, 0};
    } else {
        date.year = atoi(p);
    }

    p = strtok(NULL, "-/");

    if (p == NULL) {
        return (Date){0, 0, 0};
    } else {
        date.month = atoi(p);
    }

    p = strtok(NULL, "-/");

    if (p == NULL) {
        return (Date){0, 0, 0};
    } else {
        date.day = atoi(p);
    }

    return date;
}

void print_date(Date date) {
    printf("%02d-%02d-%04d\n", date.month, date.day, date.year);
}

int main(void) {
    char str[MAX_STR_LEN];
    Date date;

    while (true) {
        printf("Enter a date (YYYY-MM-DD): ");

        if (fgets(str, MAX_STR_LEN, stdin) == NULL) {
            break;
        }

        str[strcspn(str, "\n")] = '\0';

        if (str[0] == '\0') {
            continue;
        }

        date = parse_date(str);

        if (date.year == 0 || date.month == 0 || date.day == 0) {
            printf("Invalid date.\n");
        } else if (date.month < 1 || date.month > 12) {
            printf("Invalid month.\n");
        } else if (date.day < 1 || date.day > days_in_month(date.year, date.month)) {
            printf("Invalid day.\n");
        } else {
            print_date(date);
        }
    }

    return 0;
}