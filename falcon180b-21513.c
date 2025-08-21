//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the number of cycles the traffic light should run for
#define NUM_CYCLES 10

// Define the current state of the traffic light
int current_state = RED;

// Define the current cycle of the traffic light
int current_cycle = 0;

// Define the start time of the traffic light
struct timespec start_time;

// Define the end time of the traffic light
struct timespec end_time;

// Function to initialize the start and end times based on the current time
void initialize_times() {
    clock_gettime(CLOCK_REALTIME, &start_time);
    end_time = start_time;
    end_time.tv_sec += RED_DURATION + YELLOW_DURATION + GREEN_DURATION;
}

// Function to print the current state of the traffic light
void print_state() {
    switch (current_state) {
        case RED:
            printf("Traffic light is red.\n");
            break;
        case YELLOW:
            printf("Traffic light is yellow.\n");
            break;
        case GREEN:
            printf("Traffic light is green.\n");
            break;
    }
}

// Function to update the state of the traffic light
void update_state() {
    switch (current_state) {
        case RED:
            current_state = YELLOW;
            break;
        case YELLOW:
            current_state = GREEN;
            break;
        case GREEN:
            current_state = RED;
            break;
    }
}

// Function to run the traffic light for a certain number of cycles
void run_traffic_light(int num_cycles) {
    for (int i = 0; i < num_cycles; i++) {
        initialize_times();
        while (difftime(end_time.tv_sec, start_time.tv_sec) >= 0) {
            print_state();
            sleep(1);
            update_state();
        }
        printf("\n");
    }
}

int main() {
    run_traffic_light(NUM_CYCLES);
    return 0;
}