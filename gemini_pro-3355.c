//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MONTHS 12
#define DAYS_IN_MONTH 31

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char *name;
    int days;
} Month;

Month months[] = {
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

int is_leap_year(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

int days_in_year(int year) {
    return is_leap_year(year) ? 366 : 365;
}

int days_in_month(int month, int year) {
    if (month == 2 && is_leap_year(year)) {
        return 29;
    } else {
        return months[month - 1].days;
    }
}

Date add_days(Date date, int days) {
    date.day += days;
    while (date.day > days_in_month(date.month, date.year)) {
        date.day -= days_in_month(date.month, date.year);
        date.month++;
        if (date.month > MONTHS) {
            date.month = 1;
            date.year++;
        }
    }
    return date;
}

Date subtract_days(Date date, int days) {
    date.day -= days;
    while (date.day <= 0) {
        date.month--;
        if (date.month < 1) {
            date.month = MONTHS;
            date.year--;
        }
        date.day += days_in_month(date.month, date.year);
    }
    return date;
}

int days_between(Date date1, Date date2) {
    int days = 0;
    while (date1.year != date2.year || date1.month != date2.month || date1.day != date2.day) {
        date1 = add_days(date1, 1);
        days++;
    }
    return days;
}

void print_date(Date date) {
    printf("%02d/%02d/%04d\n", date.day, date.month, date.year);
}

int main() {
    Date date1 = {1, 1, 2000};
    Date date2 = {31, 12, 2000};
    printf("Date 1: ");
    print_date(date1);
    printf("Date 2: ");
    print_date(date2);
    printf("Days between: %d\n", days_between(date1, date2));
    return 0;
}