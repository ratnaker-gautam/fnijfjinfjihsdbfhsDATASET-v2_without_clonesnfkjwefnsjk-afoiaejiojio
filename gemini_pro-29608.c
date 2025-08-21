//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int year;
    int month;
    int day;
} Date;

int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

int isLeapYear(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

int daysInYear(int year) {
    return isLeapYear(year) ? 366 : 365;
}

int daysBetweenDates(Date date1, Date date2) {
    int days = 0;

    // Add days from date1 to the end of the year
    for (int i = date1.month; i < 12; i++) {
        days += daysInMonth[i];
    }
    days += date1.day;

    // Subtract days from date2 to the beginning of the year
    for (int i = 0; i < date2.month; i++) {
        days -= daysInMonth[i];
    }
    days -= date2.day;

    // Add days from the start of date1's year to the end of date2's year
    for (int i = date1.year + 1; i < date2.year; i++) {
        days += daysInYear(i);
    }

    return days;
}

int main() {
    Date date1 = {2020, 3, 15};
    Date date2 = {2021, 5, 10};

    int days = daysBetweenDates(date1, date2);

    printf("The number of days between %d-%d-%d and %d-%d-%d is %d\n", date1.year, date1.month, date1.day, date2.year, date2.month, date2.day, days);

    return 0;
}