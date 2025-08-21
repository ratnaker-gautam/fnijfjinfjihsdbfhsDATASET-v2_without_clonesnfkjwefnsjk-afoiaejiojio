//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEARS 10000

struct time_traveler {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
};

void print_time(struct time_traveler *tt) {
    printf("%d/%d/%d %d:%d:%d\n", tt->year, tt->month, tt->day, tt->hour, tt->minute, tt->second);
}

void travel_to_future(struct time_traveler *tt, int years) {
    tt->year += years;
    if (tt->year >= MAX_YEARS) {
        tt->year = MAX_YEARS - 1;
    }
    printf("Traveled %d years into the future to ", years);
    print_time(tt);
}

void travel_to_past(struct time_traveler *tt, int years) {
    tt->year -= years;
    if (tt->year <= 0) {
        tt->year = 1;
    }
    printf("Traveled %d years into the past to ", years);
    print_time(tt);
}

int main() {
    struct time_traveler tt;
    tt.year = 2023;
    tt.month = 2;
    tt.day = 28;
    tt.hour = 12;
    tt.minute = 30;
    tt.second = 0;

    print_time(&tt);

    travel_to_future(&tt, 10);
    travel_to_past(&tt, 5);

    return 0;
}