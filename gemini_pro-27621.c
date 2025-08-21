//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state (in seconds)
#define RED_DURATION 10
#define YELLOW_DURATION 2
#define GREEN_DURATION 15

// Initialize the traffic light state to RED
int state = RED;

// Initialize the time remaining in the current state (in seconds)
int time_remaining = RED_DURATION;

int main() {
    // Run the traffic light controller forever
    while (1) {
        // Display the current state of the traffic light
        printf("Current state: ");
        switch (state) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
        }

        // Decrement the time remaining in the current state
        time_remaining--;

        // If the time remaining in the current state is 0, transition to the next state
        if (time_remaining == 0) {
            switch (state) {
                case RED:
                    state = GREEN;
                    time_remaining = GREEN_DURATION;
                    break;
                case YELLOW:
                    state = RED;
                    time_remaining = RED_DURATION;
                    break;
                case GREEN:
                    state = YELLOW;
                    time_remaining = YELLOW_DURATION;
                    break;
            }
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}