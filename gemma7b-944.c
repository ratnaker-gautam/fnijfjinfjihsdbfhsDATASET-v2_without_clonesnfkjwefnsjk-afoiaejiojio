//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVEL_DISTANCE 100

typedef struct TimeTravelData {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} TimeTravelData;

TimeTravelData generateTimeTravelData() {
    TimeTravelData data;
    srand(time(NULL));

    // Set random year between 1900 and 2500
    data.year = 1900 + rand() % 1601;

    // Set random month between 1 and 12
    data.month = rand() % 12 + 1;

    // Set random day between 1 and the number of days in the month
    data.day = rand() % getDaysInMonth(data.month, data.year) + 1;

    // Set random hour between 0 and 23
    data.hour = rand() % 24;

    // Set random minute between 0 and 59
    data.minute = rand() % 60;

    // Set random second between 0 and 59
    data.second = rand() % 60;

    return data;
}

int getDaysInMonth(int month, int year) {
    switch (month) {
        case 1:
            return 31;
        case 2:
            return 28;
        case 3:
            return 31;
        case 4:
            return 30;
        case 5:
            return 31;
        case 6:
            return 30;
        case 7:
            return 31;
        case 8:
            return 31;
        case 9:
            return 30;
        case 10:
            return 31;
        case 11:
            return 30;
        case 12:
            return 31;
        default:
            return 0;
    }
}

int main() {
    TimeTravelData data = generateTimeTravelData();

    printf("Year: %d\n", data.year);
    printf("Month: %d\n", data.month);
    printf("Day: %d\n", data.day);
    printf("Hour: %d\n", data.hour);
    printf("Minute: %d\n", data.minute);
    printf("Second: %d\n", data.second);

    return 0;
}