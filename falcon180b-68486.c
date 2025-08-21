//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    // Initialize variables
    int year = 2022;
    int month = 1;
    int day = 1;
    int hour = 0;
    int minute = 0;
    int second = 0;

    // Define time travel function
    void timeTravel(int direction) {
        switch (direction) {
            case 1: // Forward
                printf("Traveling forward in time...\n");
                year += 100;
                month += 6;
                day += 12;
                hour += 24;
                minute += 60;
                second += 60;
                break;
            case -1: // Backward
                printf("Traveling backward in time...\n");
                year -= 100;
                month -= 6;
                day -= 12;
                hour -= 24;
                minute -= 60;
                second -= 60;
                break;
            default:
                printf("Invalid direction.\n");
        }
    }

    // Define time display function
    void displayTime() {
        printf("Year: %d\n", year);
        printf("Month: %d\n", month);
        printf("Day: %d\n", day);
        printf("Hour: %d\n", hour);
        printf("Minute: %d\n", minute);
        printf("Second: %d\n", second);
    }

    // Main program loop
    while (1) {
        // Display current time
        displayTime();

        // Prompt user for input
        printf("Enter direction (1 for forward, -1 for backward): ");
        int direction = rand() % 2 * 2 - 1;

        // Time travel
        timeTravel(direction);

        // Pause for effect
        sleep(1);
    }

    return 0;
}