//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Time;

Time randomTime() {
    Time time;
    time.year = rand() % 2023;
    time.month = rand() % 12;
    time.day = rand() % 31;
    time.hour = rand() % 24;
    time.minute = rand() % 60;
    time.second = rand() % 60;
    return time;
}

void printTime(Time time) {
    printf("%d-%02d-%02d %02d:%02d:%02d\n", time.year, time.month, time.day, time.hour, time.minute, time.second);
}

int main() {
    srand(time(NULL));

    Time now = randomTime();
    Time destination = randomTime();

    printf("Current time: ");
    printTime(now);

    printf("Destination time: ");
    printTime(destination);

    int years = destination.year - now.year;
    int months = destination.month - now.month;
    int days = destination.day - now.day;
    int hours = destination.hour - now.hour;
    int minutes = destination.minute - now.minute;
    int seconds = destination.second - now.second;

    if (seconds < 0) {
        seconds += 60;
        minutes--;
    }
    if (minutes < 0) {
        minutes += 60;
        hours--;
    }
    if (hours < 0) {
        hours += 24;
        days--;
    }
    if (days < 0) {
        days += 31;
        months--;
    }
    if (months < 0) {
        months += 12;
        years--;
    }

    printf("You will travel %d years, %d months, %d days, %d hours, %d minutes, and %d seconds into the future.\n", years, months, days, hours, minutes, seconds);

    return 0;
}