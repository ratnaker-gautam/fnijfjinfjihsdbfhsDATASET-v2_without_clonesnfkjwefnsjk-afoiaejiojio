//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TIME_SPEED 1000 // Speed of time in milliseconds
#define TIME_MAX 1000 // Maximum time value
#define TIME_MIN 0 // Minimum time value

struct Time {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
    int microsecond;
};

void time_increment(struct Time* time, int speed) {
    time->second += speed;
    if (time->second >= 60) {
        time->second -= 60;
        time->minute++;
    }
    if (time->minute >= 60) {
        time->minute -= 60;
        time->hour++;
    }
    if (time->hour >= 24) {
        time->hour -= 24;
        time->day++;
    }
    if (time->day > 28) {
        time->day = 1;
        time->month++;
    }
    if (time->month > 12) {
        time->month = 1;
        time->year++;
    }
}

void time_display(struct Time* time) {
    printf("Year: %d\n", time->year);
    printf("Month: %d\n", time->month);
    printf("Day: %d\n", time->day);
    printf("Hour: %d\n", time->hour);
    printf("Minute: %d\n", time->minute);
    printf("Second: %d\n", time->second);
    printf("Microsecond: %d\n", time->microsecond);
}

int main() {
    struct Time time = {0};
    time.year = 2021;
    time.month = 9;
    time.day = 1;
    time.hour = 12;
    time.minute = 0;
    time.second = 0;
    time.microsecond = 0;

    int speed = TIME_SPEED;
    int max_time = TIME_MAX;
    int min_time = TIME_MIN;

    while (1) {
        time_increment(&time, speed);
        time_display(&time);

        if (time.second == 0 && time.minute == 0 && time.hour == 0 && time.day == 0 && time.month == 0 && time.year == 0) {
            break;
        }

        if (time.year > max_time || time.year < min_time) {
            printf("Time limit reached.\n");
            break;
        }
    }

    return 0;
}