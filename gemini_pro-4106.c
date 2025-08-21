//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int year;
    int month;
    int day;
} Date;

// Calculate the Julian day number for a given date.
int julian_day(Date date) {
    int a = (14 - date.month) / 12;
    int y = date.year + 4800 - a;
    int m = date.month + 12 * a - 3;
    return date.day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045;
}

// Calculate the date for a given Julian day number.
Date date_from_julian_day(int julian_day) {
    int a, b, c, d, e, f, g, h, i, j, k, l, m, n, p, q;
    julian_day += 32044;
    a = julian_day + 1372;
    b = (a * 4) / 146097;
    c = a - (100 * b);
    d = c / 306001;
    e = c - (d * 306001);
    f = e / 365243;
    g = e - (f * 365243);
    h = g / 1461;
    i = g - (h * 1461);
    j = i / 365;
    k = i - (j * 365);
    l = k / 30;
    m = k - (l * 30);
    n = l - (m / 2);
    p = m - (n * 2) + 1;
    q = n + 2;
    return (Date) {
        .year = b * 100 + f,
        .month = q,
        .day = p
    };
}

// Print a list of dates for a given range of Julian day numbers.
void print_dates(int start_julian_day, int end_julian_day) {
    Date date;
    for (int julian_day = start_julian_day; julian_day <= end_julian_day; julian_day++) {
        date = date_from_julian_day(julian_day);
        printf("%d-%02d-%02d\n", date.year, date.month, date.day);
    }
}

// Get a random date within a given range of Julian day numbers.
Date random_date(int start_julian_day, int end_julian_day) {
    int julian_day = start_julian_day + (rand() % (end_julian_day - start_julian_day + 1));
    return date_from_julian_day(julian_day);
}

// Simulate time travel by randomly jumping between dates within a given range.
void time_travel(int start_julian_day, int end_julian_day, int num_jumps) {
    Date date = random_date(start_julian_day, end_julian_day);
    printf("Starting at %d-%02d-%02d\n", date.year, date.month, date.day);
    for (int i = 0; i < num_jumps; i++) {
        date = random_date(start_julian_day, end_julian_day);
        printf("Jumping to %d-%02d-%02d\n", date.year, date.month, date.day);
    }
}

int main() {
    srand(time(NULL));
    int start_julian_day = julian_day((Date) { .year = 1970, .month = 1, .day = 1 });
    int end_julian_day = julian_day((Date) { .year = 2023, .month = 12, .day = 31 });
    print_dates(start_julian_day, end_julian_day);
    time_travel(start_julian_day, end_julian_day, 10);
    return 0;
}