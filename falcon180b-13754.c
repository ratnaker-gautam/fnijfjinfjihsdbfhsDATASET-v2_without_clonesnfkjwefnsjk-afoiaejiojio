//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each traffic light state in seconds
#define RED_DURATION 30
#define YELLOW_DURATION 5
#define GREEN_DURATION 30

// Define the total duration of the traffic light cycle in seconds
#define CYCLE_DURATION (RED_DURATION + YELLOW_DURATION + GREEN_DURATION)

int main() {
    int state = RED;
    int duration = RED_DURATION;
    int cycle_count = 0;

    while (1) {
        // Print the current state of the traffic light
        switch (state) {
            case RED:
                printf("STOP! The light is red.\n");
                break;
            case YELLOW:
                printf("SLOW DOWN! The light is yellow.\n");
                break;
            case GREEN:
                printf("GO! The light is green.\n");
                break;
        }

        // Wait for the duration of the current state
        sleep(duration);

        // Change to the next state in the cycle
        switch (state) {
            case RED:
                state = GREEN;
                break;
            case YELLOW:
                state = RED;
                break;
            case GREEN:
                state = YELLOW;
                break;
        }

        // Reset the duration for the next state
        duration = (state == RED)? RED_DURATION : GREEN_DURATION;

        // Increment the cycle count
        cycle_count++;

        // Reset the cycle count and state after the green light
        if (cycle_count == CYCLE_DURATION) {
            cycle_count = 0;
            state = RED;
        }
    }

    return 0;
}