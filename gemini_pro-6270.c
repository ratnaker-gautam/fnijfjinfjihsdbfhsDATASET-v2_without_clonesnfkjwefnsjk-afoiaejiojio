//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int year;
    int month;
    int day;
} date;

void print_date(date d) {
    printf("%d-%d-%d\n", d.year, d.month, d.day);
}

date add_days(date d, int days) {
    d.day += days;
    while (d.day > 30) {
        d.day -= 30;
        d.month++;
    }
    while (d.month > 12) {
        d.month -= 12;
        d.year++;
    }
    return d;
}

date subtract_days(date d, int days) {
    d.day -= days;
    while (d.day < 1) {
        d.month--;
        d.day += 30;
    }
    while (d.month < 1) {
        d.month += 12;
        d.year--;
    }
    return d;
}

int main() {
    srand(time(NULL));

    date d = {
        .year = 2023,
        .month = 1,
        .day = 1
    };

    int days = rand() % 365;

    printf("Original date: ");
    print_date(d);

    printf("Adding %d days: ", days);
    d = add_days(d, days);
    print_date(d);

    printf("Subtracting %d days: ", days);
    d = subtract_days(d, days);
    print_date(d);

    return 0;
}