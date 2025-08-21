//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

typedef struct Date {
    int day;
    int month;
    int year;
} Date;

Date dateFromInt(int n) {
    Date d;
    d.year = n / 10000;
    n %= 10000;
    d.month = n / 100;
    n %= 100;
    d.day = n;
    return d;
}

int dateToInt(Date d) {
    return d.year * 10000 + d.month * 100 + d.day;
}

Date addDays(Date d, int n) {
    d.day += n;
    while (d.day > 31) {
        d.day -= 31;
        d.month++;
    }
    while (d.month > 12) {
        d.month -= 12;
        d.year++;
    }
    return d;
}

Date subtractDays(Date d, int n) {
    d.day -= n;
    while (d.day < 1) {
        d.month--;
        if (d.month < 1) {
            d.year--;
            d.month = 12;
        }
        d.day = 31;
    }
    return d;
}

int daysBetween(Date d1, Date d2) {
    if (d1.year > d2.year) {
        return daysBetween(d2, d1);
    }
    if (d1.year == d2.year) {
        if (d1.month > d2.month) {
            return daysBetween(d2, d1);
        }
        if (d1.month == d2.month) {
            if (d1.day > d2.day) {
                return daysBetween(d2, d1);
            }
        }
    }
    int days = d2.day - d1.day;
    int months = d2.month - d1.month;
    int years = d2.year - d1.year;
    return days + months * 31 + years * 365;
}

int main() {
    Date d1 = dateFromInt(20230308);
    Date d2 = dateFromInt(20230405);
    printf("%d\n", daysBetween(d1, d2));
    return 0;
}