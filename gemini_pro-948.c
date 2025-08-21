//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Define the states of the traffic light
enum state {RED, YELLOW, GREEN};

// Define the duration of each state (in seconds)
int state_durations[] = {10, 5, 15};

// Define the number of states
int num_states = sizeof(state_durations) / sizeof(int);

// Function to print the current state of the traffic light
void print_state(enum state state) {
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
}

// Function to run the traffic light controller
void run_traffic_light_controller() {
    // Initialize the state to RED
    enum state state = RED;

    // Loop forever
    while (1) {
        // Print the current state of the traffic light
        print_state(state);

        // Sleep for the duration of the current state
        sleep(state_durations[state]);

        // Update the state to the next state
        state = (state + 1) % num_states;
    }
}

// Main function
int main() {
    // Run the traffic light controller
    run_traffic_light_controller();

    return 0;
}