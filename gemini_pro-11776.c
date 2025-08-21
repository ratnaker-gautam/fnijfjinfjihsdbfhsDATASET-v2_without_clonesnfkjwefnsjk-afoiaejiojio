//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to represent a time traveler
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} TimeTraveler;

// Define a function to generate a random time
TimeTraveler generateRandomTime() {
    TimeTraveler timeTraveler;

    // Generate a random year between 1900 and 2100
    timeTraveler.year = rand() % (2100 - 1900 + 1) + 1900;

    // Generate a random month between 1 and 12
    timeTraveler.month = rand() % 12 + 1;

    // Generate a random day between 1 and 31
    timeTraveler.day = rand() % 31 + 1;

    // Generate a random hour between 0 and 23
    timeTraveler.hour = rand() % 24;

    // Generate a random minute between 0 and 59
    timeTraveler.minute = rand() % 60;

    // Generate a random second between 0 and 59
    timeTraveler.second = rand() % 60;

    return timeTraveler;
}

// Define a function to print a time traveler
void printTimeTraveler(TimeTraveler timeTraveler) {
    printf("Year: %d\n", timeTraveler.year);
    printf("Month: %d\n", timeTraveler.month);
    printf("Day: %d\n", timeTraveler.day);
    printf("Hour: %d\n", timeTraveler.hour);
    printf("Minute: %d\n", timeTraveler.minute);
    printf("Second: %d\n", timeTraveler.second);
}

// Define a function to simulate time travel
void simulateTimeTravel() {
    // Generate a random time
    TimeTraveler timeTraveler = generateRandomTime();

    // Print the original time
    printf("Original time:\n");
    printTimeTraveler(timeTraveler);

    // Simulate time travel by adding a random number of seconds to the time
    int seconds = rand() % 10000000;
    timeTraveler.second += seconds;

    // Handle the case where the number of seconds is greater than 60
    while (timeTraveler.second >= 60) {
        timeTraveler.second -= 60;
        timeTraveler.minute++;
    }

    // Handle the case where the number of minutes is greater than 60
    while (timeTraveler.minute >= 60) {
        timeTraveler.minute -= 60;
        timeTraveler.hour++;
    }

    // Handle the case where the number of hours is greater than 24
    while (timeTraveler.hour >= 24) {
        timeTraveler.hour -= 24;
        timeTraveler.day++;
    }

    // Handle the case where the number of days is greater than the number of days in the month
    while (timeTraveler.day > 31) {
        timeTraveler.day -= 31;
        timeTraveler.month++;
    }

    // Handle the case where the number of months is greater than 12
    while (timeTraveler.month > 12) {
        timeTraveler.month -= 12;
        timeTraveler.year++;
    }

    // Print the new time
    printf("New time:\n");
    printTimeTraveler(timeTraveler);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate time travel
    simulateTimeTravel();

    return 0;
}