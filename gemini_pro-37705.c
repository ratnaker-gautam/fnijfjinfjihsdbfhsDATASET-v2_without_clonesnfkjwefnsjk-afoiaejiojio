//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: puzzling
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
    // Generate a random time between 1900 and 2100.
    Time time = {
        .year = (rand() % (2100 - 1900)) + 1900,
        .month = (rand() % 12) + 1,
        .day = (rand() % 31) + 1,
        .hour = (rand() % 24),
        .minute = (rand() % 60),
        .second = (rand() % 60)
    };
    return time;
}

void printTime(Time time) {
    // Print the time in a human-readable format.
    printf("%04d-%02d-%02d %02d:%02d:%02d\n",
        time.year, time.month, time.day, time.hour, time.minute, time.second);
}

int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Generate a random starting time.
    Time startingTime = randomTime();

    // Generate a random time to travel to.
    Time endingTime = randomTime();

    // Print the starting time and the ending time.
    printf("Starting time: ");
    printTime(startingTime);
    printf("Ending time: ");
    printTime(endingTime);

    // Calculate the time difference between the starting time and the ending time.
    int dayDifference = endingTime.day - startingTime.day;
    int monthDifference = endingTime.month - startingTime.month;
    int yearDifference = endingTime.year - startingTime.year;

    // Print the time difference.
    printf("Time difference: %d years, %d months, %d days\n", yearDifference, monthDifference, dayDifference);

    return 0;
}