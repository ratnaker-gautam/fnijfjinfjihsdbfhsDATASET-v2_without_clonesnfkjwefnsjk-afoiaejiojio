//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the states of the traffic light
enum state { RED, YELLOW, GREEN };

// Define the duration of each state (in seconds)
int durations[] = { 30, 5, 20 };

// Define the actions to take in each state
void actions(enum state state) {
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
}

// Define the state transition function
enum state transition(enum state state) {
    switch (state) {
        case RED:
            return YELLOW;
        case YELLOW:
            return GREEN;
        case GREEN:
            return RED;
    }
}

// Main function
int main() {
    // Initialize the state of the traffic light
    enum state state = RED;

    // Loop forever
    while (1) {
        // Take the actions for the current state
        actions(state);

        // Sleep for the duration of the current state
        sleep(durations[state]);

        // Transition to the next state
        state = transition(state);
    }

    return 0;
}