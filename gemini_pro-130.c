//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: genious
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long i64;

#define DAYS_IN_A_YEAR 365
#define DAYS_IN_A_MONTH 30
#define MONTHS_28_29 2
#define MONTHS_30_31 10
#define START_OF_ERA 19000101
#define END_OF_ERA 20991231

const u8 daysPerMonth[MONTHS_30_31] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31};
const u8 monthsPerYear = MONTHS_30_31 + MONTHS_28_29;

static bool isLeapYear(u16 year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

static u8 daysInMonth(u8 month, u16 year) {
    if (month == MONTHS_28_29) {
        return isLeapYear(year) ? 29 : 28;
    } else {
        return daysPerMonth[(month - 1) % MONTHS_30_31];
    }
}

static u8 daysInYear(u16 year) {
    return isLeapYear(year) ? 366 : 365;
}

static u16 yearsToDays(u16 years) {
    u16 days = 0;
    while (years--) {
        days += daysInYear(START_OF_ERA + years);
    }
    return days;
}

static u16 daysToYears(u16 days) {
    u16 years = 0;
    while (days > daysInYear(START_OF_ERA + years)) {
        days -= daysInYear(START_OF_ERA + years);
        years++;
    }
    return years;
}

static u8 daysInMonthAtStartOfYear(u8 month) {
    u8 days = 0;
    for (u8 i = 0; i < month; i++) {
        days += daysInMonth(i + 1, START_OF_ERA);
    }
    return days;
}

static u16 daysToMonths(u16 days) {
    u16 months = 0;
    while (days > daysInMonthAtStartOfYear(months + 1)) {
        days -= daysInMonthAtStartOfYear(months + 1);
        months++;
    }
    return months;
}

static u8 daysToMonthsInYear(u16 days, u16 year) {
    u8 months = 0;
    while (days > daysInMonthAtStartOfYear(months + 1)) {
        days -= daysInMonthAtStartOfYear(months + 1);
        months++;
    }
    return months;
}

static u8 daysToDaysInMonth(u16 days) {
    u8 daysInMonth = 0;
    while (days > daysInMonth) {
        daysInMonth += daysInMonthAtStartOfYear(daysToMonthsInYear(days, START_OF_ERA) + 1);
    }
    return days - daysInMonth;
}

static void printDate(u16 days) {
    u16 years = daysToYears(days);
    u16 daysInYears = yearsToDays(years);
    u16 daysLeft = days - daysInYears;
    u8 months = daysToMonths(daysLeft);
    u8 daysInMonths = daysInMonthAtStartOfYear(months + 1);
    u8 daysInMonth = daysLeft - daysInMonths;
    printf("%04u-%02u-%02u\n", START_OF_ERA + years, months + 1, daysInMonth + 1);
}

static void testDateConversion(u16 days) {
    printf("Original days: %u\n", days);
    printDate(days);
    u16 daysFromConversion = yearsToDays(daysToYears(days)) + daysInMonthAtStartOfYear(daysToMonths(days)) + daysToDaysInMonth(days);
    printf("Days after conversion: %u\n", daysFromConversion);
    printDate(daysFromConversion);
    assert(days == daysFromConversion);
}

int main() {
    testDateConversion(0);
    testDateConversion(365);
    testDateConversion(366);
    testDateConversion(730);
    testDateConversion(1095);
    testDateConversion(1460);
    testDateConversion(1825);
    testDateConversion(2190);
    testDateConversion(2555);
    testDateConversion(2920);
    testDateConversion(3285);
    testDateConversion(3650);
    testDateConversion(4015);
    testDateConversion(4380);
    testDateConversion(4745);
    testDateConversion(5110);
    testDateConversion(5475);
    testDateConversion(5840);
    testDateConversion(6205);
    testDateConversion(6570);

    srand(time(NULL));
    for (u16 i = 0; i < 1000; i++) {
        u16 days = (rand() % (END_OF_ERA - START_OF_ERA)) + START_OF_ERA;
        testDateConversion(days);
    }
    return 0;
}