//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define DAYS_IN_MONTH 30
#define MONTHS_IN_YEAR 12
#define YEARS_IN_CENTURY 100
#define CENTURIES_IN_MILLENNIUM 10
#define MILLENNIA_IN_ERA 10

typedef struct {
    int day;
    int month;
    int year;
} Date;

Date convertJulianToDate(long int julianDate) {
    Date date;

    long int a = julianDate + 32044;
    long int b = (4 * a + 3) / 1461;
    long int c = a - (1461 * b) / 4;
    long int d = (4 * c + 3) / 1460;
    long int e = c - (1460 * d) / 4;
    long int f = (5 * e + 2) / 153;
    date.day = e - (153 * f) + 1;
    date.month = f + 3 - 12 * (f / 10);
    date.year = 100 * b + d - 4800 + f / 10;

    return date;
}

long int convertDateToJulian(Date date) {
    long int a = (14 - date.month) / 12;
    long int y = date.year + 4800 - a;
    long int m = date.month + 12 * a - 3;
    long int julianDate = date.day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045;

    return julianDate;
}

int main() {
    // Input date
    Date date;
    printf("Enter the date in the format dd/mm/yyyy: ");
    scanf("%d/%d/%d", &date.day, &date.month, &date.year);

    // Convert date to Julian date
    long int julianDate = convertDateToJulian(date);

    // Convert Julian date to date
    Date newDate = convertJulianToDate(julianDate);

    // Print the converted date
    printf("The converted date is: %d/%d/%d\n", newDate.day, newDate.month, newDate.year);

    return 0;
}