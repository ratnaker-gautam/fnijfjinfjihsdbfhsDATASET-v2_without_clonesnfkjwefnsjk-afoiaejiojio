//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of seconds for each light
#define RED_LIGHT_SECONDS 30
#define YELLOW_LIGHT_SECONDS 5
#define GREEN_LIGHT_SECONDS 30

// Define the number of seconds for the full cycle
#define FULL_CYCLE_SECONDS (RED_LIGHT_SECONDS + YELLOW_LIGHT_SECONDS + GREEN_LIGHT_SECONDS)

// Define the states of the traffic light
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Define the current state of the traffic light
int current_state = RED_LIGHT;

// Define the time when the current state started
time_t current_state_start_time = 0;

// Define the function to change the state of the traffic light
void change_state(int new_state) {
    current_state = new_state;
    current_state_start_time = time(NULL);
}

// Define the function to get the elapsed time since the current state started
int get_elapsed_time() {
    time_t now = time(NULL);
    return (int)difftime(now, current_state_start_time);
}

// Define the main function
int main() {
    srand(time(NULL));

    // Initialize the traffic light to red
    change_state(RED_LIGHT);

    // Loop indefinitely
    while (1) {
        // Wait for the current state to end
        int elapsed_time = get_elapsed_time();
        if (elapsed_time >= FULL_CYCLE_SECONDS) {
            // Change to the next state
            int next_state;
            if (current_state == RED_LIGHT) {
                next_state = YELLOW_LIGHT;
            } else if (current_state == YELLOW_LIGHT) {
                next_state = GREEN_LIGHT;
            } else {
                next_state = RED_LIGHT;
            }
            change_state(next_state);
        }

        // Sleep for a short time to reduce CPU usage
        usleep(100000);
    }

    return 0;
}