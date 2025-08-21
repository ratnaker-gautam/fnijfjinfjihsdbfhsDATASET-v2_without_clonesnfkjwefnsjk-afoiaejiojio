//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states for the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 15

// Define the total duration of the traffic light cycle in seconds
#define CYCLE_DURATION (RED_DURATION + YELLOW_DURATION + GREEN_DURATION)

// Define the maximum number of cycles
#define MAX_CYCLES 10

// Define the current state of the traffic light
int state = RED;

// Define the number of cycles left
int cycles_left = MAX_CYCLES;

// Define the time when the traffic light was last changed
time_t last_change_time = 0;

// Define the function prototypes
void change_light(int new_state);
void start_cycle();

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Start the traffic light cycle
    start_cycle();

    return 0;
}

void change_light(int new_state) {
    // Change the state of the traffic light
    state = new_state;

    // Print a message indicating the new state
    switch (state) {
        case RED:
            printf("Traffic light is now red.\n");
            break;
        case YELLOW:
            printf("Traffic light is now yellow.\n");
            break;
        case GREEN:
            printf("Traffic light is now green.\n");
            break;
    }

    // Reset the timer for the new state
    time_t current_time = time(NULL);
    if (last_change_time!= 0) {
        int elapsed_time = difftime(current_time, last_change_time);
        if (elapsed_time < 0) {
            elapsed_time = 0;
        }
        last_change_time = current_time;
    } else {
        last_change_time = current_time;
    }
}

void start_cycle() {
    // Start the traffic light cycle
    int duration = CYCLE_DURATION;
    while (cycles_left > 0 && state!= RED) {
        // Wait for the current state to end
        time_t current_time = time(NULL);
        int elapsed_time = difftime(current_time, last_change_time);
        if (elapsed_time >= duration) {
            // Change to the next state
            change_light(state == GREEN? RED : GREEN);
            duration = state == RED? RED_DURATION : GREEN_DURATION;
        }

        // Check if the cycle is complete
        if (elapsed_time >= duration) {
            // Decrement the number of cycles left
            cycles_left--;

            // Print a message indicating the end of the cycle
            printf("Traffic light cycle complete.\n");

            // Wait for a random amount of time before starting the next cycle
            int wait_time = rand() % 5 + 1;
            sleep(wait_time);

            // Start the next cycle
            start_cycle();
        }

        // Sleep for a short amount of time to reduce CPU usage
        sleep(1);
    }

    // Print a message indicating the end of all cycles
    printf("All traffic light cycles complete.\n");
}