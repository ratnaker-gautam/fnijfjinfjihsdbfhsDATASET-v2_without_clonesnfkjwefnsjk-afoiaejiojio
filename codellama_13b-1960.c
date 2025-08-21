//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct TimeTraveler {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
};

void printCurrentTime(struct TimeTraveler time) {
    printf("Current Time: %d-%d-%d %d:%d:%d\n", time.year, time.month, time.day, time.hour, time.minute, time.second);
}

void travelToFuture(struct TimeTraveler *time, int years) {
    time->year += years;
    if (time->month == 2 && time->day == 29) {
        time->day = 28;
    }
    if (time->month == 4 || time->month == 6 || time->month == 9 || time->month == 11) {
        if (time->day == 31) {
            time->day = 30;
        }
    }
}

void travelToPast(struct TimeTraveler *time, int years) {
    time->year -= years;
    if (time->month == 3 && time->day == 1) {
        time->day = 2;
    }
    if (time->month == 5 || time->month == 7 || time->month == 10 || time->month == 12) {
        if (time->day == 31) {
            time->day = 30;
        }
    }
}

int main() {
    struct TimeTraveler currentTime;
    currentTime.year = 2023;
    currentTime.month = 3;
    currentTime.day = 21;
    currentTime.hour = 12;
    currentTime.minute = 0;
    currentTime.second = 0;

    printCurrentTime(currentTime);

    travelToFuture(&currentTime, 5);
    printCurrentTime(currentTime);

    travelToPast(&currentTime, 10);
    printCurrentTime(currentTime);

    return 0;
}