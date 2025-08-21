//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defining the states of the traffic lights
#define RED 0
#define YELLOW 1
#define GREEN 2

// Defining the duration of each state
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 20

// Defining the total duration of the cycle
#define CYCLE_DURATION (RED_DURATION + YELLOW_DURATION + GREEN_DURATION)

// Defining the number of cycles to simulate
#define NUM_CYCLES 10

// Defining the start time of the simulation
#define START_TIME 0

// Defining the current state of the traffic lights
int current_state = RED;

// Defining the start time of the current state
time_t start_time = 0;

// Defining the function to change the state of the traffic lights
void change_state(int new_state) {
    if (current_state == new_state) {
        return;
    }
    current_state = new_state;
    start_time = time(NULL);
    printf("Changing state to %s\n", (current_state == RED)? "RED" : (current_state == YELLOW)? "YELLOW" : "GREEN");
}

// Defining the function to simulate the traffic lights
void simulate_traffic_lights() {
    for (int i = 0; i < NUM_CYCLES; i++) {
        change_state(RED);
        sleep(RED_DURATION);
        change_state(YELLOW);
        sleep(YELLOW_DURATION);
        change_state(GREEN);
        sleep(GREEN_DURATION);
    }
}

// Defining the main function
int main() {
    // Seeding the random number generator
    srand(time(NULL));

    // Starting the simulation
    simulate_traffic_lights();

    return 0;
}