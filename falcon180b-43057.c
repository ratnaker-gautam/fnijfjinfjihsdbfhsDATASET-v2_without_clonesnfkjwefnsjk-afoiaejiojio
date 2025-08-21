//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3

// Define the duration of each state in seconds
#define GREEN_DURATION 30
#define YELLOW_DURATION 5
#define RED_DURATION 20

int main() {
    int state = GREEN_LIGHT; // Initialize the state to green
    int duration = GREEN_DURATION; // Initialize the duration to green duration

    while (1) {
        // Print the current state of the traffic light
        printf("The current state of the traffic light is: ");
        switch (state) {
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case RED_LIGHT:
                printf("Red\n");
                break;
            default:
                printf("Invalid\n");
        }

        // Update the duration of the current state
        if (duration > 0) {
            duration--;
        } else {
            // Change the state of the traffic light
            switch (state) {
                case GREEN_LIGHT:
                    state = YELLOW_LIGHT;
                    duration = YELLOW_DURATION;
                    break;
                case YELLOW_LIGHT:
                    state = RED_LIGHT;
                    duration = RED_DURATION;
                    break;
                case RED_LIGHT:
                    state = GREEN_LIGHT;
                    duration = GREEN_DURATION;
                    break;
            }
        }

        // Wait for the duration of the current state
        sleep(duration);
    }

    return 0;
}