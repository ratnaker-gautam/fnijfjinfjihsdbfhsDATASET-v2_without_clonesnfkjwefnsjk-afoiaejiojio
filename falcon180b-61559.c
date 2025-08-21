//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define STATE_DURATION 10

// Define the number of states in the traffic light cycle
#define NUM_STATES 3

// Define the duration of the full cycle in seconds
#define CYCLE_DURATION (STATE_DURATION * NUM_STATES)

// Define the traffic light state
int state = RED;

// Define the start time of the current state
time_t start_time;

// Define the function to change the state of the traffic light
void change_state() {
    time_t current_time = time(NULL);
    if (difftime(current_time, start_time) >= STATE_DURATION) {
        state = (state + 1) % NUM_STATES;
        start_time = current_time;
    }
}

// Define the function to print the current state of the traffic light
void print_state() {
    switch (state) {
        case RED:
            printf("Traffic light is red\n");
            break;
        case YELLOW:
            printf("Traffic light is yellow\n");
            break;
        case GREEN:
            printf("Traffic light is green\n");
            break;
    }
}

// Define the main function
int main() {
    srand(time(NULL));

    // Initialize the start time of the first state
    start_time = time(NULL);

    while (1) {
        change_state();
        print_state();
        sleep(1);
    }

    return 0;
}