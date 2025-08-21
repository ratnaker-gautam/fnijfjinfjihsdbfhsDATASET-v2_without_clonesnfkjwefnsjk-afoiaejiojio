//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVEL 10

typedef struct {
    int year;
    int month;
    int day;
} Date;

Date travelToPast(Date date, int years) {
    date.year -= years;
    return date;
}

Date travelToFuture(Date date, int years) {
    date.year += years;
    return date;
}

void timeTravelSimulator(Date date, int years) {
    if (years == 0) {
        printf("You have arrived at your destination.\n");
        return;
    }

    if (years < 0) {
        date = travelToPast(date, -years);
    } else {
        date = travelToFuture(date, years);
    }

    printf("You have travelled to the year %d.\n", date.year);

    int newYears = rand() % 11 - 5;
    timeTravelSimulator(date, newYears);
}

int main() {
    srand(time(NULL));

    Date date;
    date.year = 2023;
    date.month = 1;
    date.day = 1;

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You are currently in the year %d.\n", date.year);

    int years = rand() % 11 - 5;
    timeTravelSimulator(date, years);

    return 0;
}