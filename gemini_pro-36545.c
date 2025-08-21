//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light durations
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the traffic light state machine
int state = RED;

// Define the main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Run the traffic light controller forever
    while (1) {
        // Display the current traffic light state
        switch (state) {
            case RED:
                printf("Red light is on\n");
                break;
            case YELLOW:
                printf("Yellow light is on\n");
                break;
            case GREEN:
                printf("Green light is on\n");
                break;
        }

        // Sleep for the current traffic light duration
        switch (state) {
            case RED:
                sleep(RED_DURATION);
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                break;
        }

        // Change the traffic light state
        state = (state + 1) % 3;
    }

    return 0;
}