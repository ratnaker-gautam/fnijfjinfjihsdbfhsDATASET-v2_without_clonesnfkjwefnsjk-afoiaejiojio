//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVEL 100

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Time;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a random time machine
    Time timeMachine;
    timeMachine.year = 1900 + rand() % (2023 - 1900);
    timeMachine.month = 1 + rand() % 12;
    timeMachine.day = 1 + rand() % 31;
    timeMachine.hour = 0 + rand() % 24;
    timeMachine.minute = 0 + rand() % 60;
    timeMachine.second = 0 + rand() % 60;

    // Print the initial time
    printf("Initial time: %d-%02d-%02d %02d:%02d:%02d\n", timeMachine.year, timeMachine.month, timeMachine.day, timeMachine.hour, timeMachine.minute, timeMachine.second);

    // Travel through time
    for (int i = 0; i < MAX_TIME_TRAVEL; i++) {
        // Randomly travel forward or backward in time
        int direction = rand() % 2;
        int amount = 1 + rand() % 100;

        if (direction == 0) { // Travel forward in time
            timeMachine.year += amount;
        } else { // Travel backward in time
            timeMachine.year -= amount;
        }

        // Check if the time is valid
        if (timeMachine.year < 1900 || timeMachine.year > 2023) {
            printf("Invalid time: %d-%02d-%02d %02d:%02d:%02d\n", timeMachine.year, timeMachine.month, timeMachine.day, timeMachine.hour, timeMachine.minute, timeMachine.second);
            break;
        }

        // Print the time
        printf("Time: %d-%02d-%02d %02d:%02d:%02d\n", timeMachine.year, timeMachine.month, timeMachine.day, timeMachine.hour, timeMachine.minute, timeMachine.second);
    }

    return 0;
}