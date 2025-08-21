//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the states of the traffic light
enum state {
    RED,
    YELLOW,
    GREEN
};

// Define the duration of each state in seconds
int state_durations[] = {
    30,
    5,
    45
};

// Define the number of states
int num_states = sizeof(state_durations) / sizeof(int);

// Get the current time in seconds
int get_time() {
    return time(NULL);
}

// Get the current state of the traffic light
enum state get_current_state(int time) {
    int elapsed_time = time % (state_durations[0] + state_durations[1] + state_durations[2]);
    if (elapsed_time < state_durations[0]) {
        return RED;
    } else if (elapsed_time < state_durations[0] + state_durations[1]) {
        return YELLOW;
    } else {
        return GREEN;
    }
}

// Print the current state of the traffic light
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

// Main function
int main() {
    // Get the current time
    int time = get_time();

    // Get the current state of the traffic light
    enum state state = get_current_state(time);

    // Print the current state of the traffic light
    print_state(state);

    // Loop until the user exits the program
    while (true) {
        // Get the current time
        time = get_time();

        // Get the current state of the traffic light
        enum state state = get_current_state(time);

        // Print the current state of the traffic light
        print_state(state);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}