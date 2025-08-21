//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Forward declarations
void print_gregorian(struct tm *t);
void print_julian(struct tm *t);
bool is_leap_year(int year);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random date
    int year = rand() % 2000 + 1;  // Between 1 and 2000
    int month = rand() % 12 + 1;   // Between 1 and 12
    int day = rand() % 31 + 1;    // Between 1 and 31

    // Create a tm struct for the Gregorian date
    struct tm gregorian = {
        .tm_year = year - 1900,  // tm_year is the number of years since 1900
        .tm_mon = month - 1,    // tm_mon is the month (0-11)
        .tm_mday = day,         // tm_mday is the day of the month (1-31)
    };

    // Convert the Gregorian date to a Julian date
    struct tm julian;
    julian.tm_year = gregorian.tm_year;
    julian.tm_mon = gregorian.tm_mon;
    julian.tm_mday = gregorian.tm_mday;
    if (month <= 2) {
        julian.tm_year -= 1;
    } else if (month == 2 && day < 29) {
        julian.tm_year -= 1;
    }
    julian.tm_mday += 10;
    if (is_leap_year(year) && month > 2) {
        julian.tm_mday += 1;
    }

    // Print the Gregorian date
    printf("Gregorian date: ");
    print_gregorian(&gregorian);

    // Print the Julian date
    printf("Julian date: ");
    print_julian(&julian);

    return 0;
}

void print_gregorian(struct tm *t) {
    printf("%d-%02d-%02d\n", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
}

void print_julian(struct tm *t) {
    printf("%d-%02d-%02d\n", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
}

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}