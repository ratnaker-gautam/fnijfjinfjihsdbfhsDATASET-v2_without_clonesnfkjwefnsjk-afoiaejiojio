//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the total duration of the traffic light cycle in seconds
#define TOTAL_DURATION (RED_DURATION + YELLOW_DURATION + GREEN_DURATION)

// Define the function to print the current state of the traffic light
void print_state(int state) {
    switch (state) {
        case RED:
            printf("Red\n");
            break;
        case YELLOW:
            printf("Yellow\n");
            break;
        case GREEN:
            printf("Green\n");
            break;
        default:
            printf("Invalid state\n");
            break;
    }
}

// Define the recursive function to control the traffic light
void traffic_light_controller(int state, int duration) {
    // Print the current state of the traffic light
    print_state(state);

    // Check if the duration of the current state is over
    if (duration == 0) {
        // Change to the next state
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
            default:
                state = RED;
                break;
        }
        // Reset the duration of the new state
        duration = TOTAL_DURATION;
    } else {
        // Decrement the duration of the current state
        duration--;
    }

    // Call the function recursively with the new state and duration
    traffic_light_controller(state, duration);
}

// Define the main function
int main() {
    int state = RED;
    int duration = RED_DURATION;

    // Call the traffic light controller function
    traffic_light_controller(state, duration);

    return 0;
}