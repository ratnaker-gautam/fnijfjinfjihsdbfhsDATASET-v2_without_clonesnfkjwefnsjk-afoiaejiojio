//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define time intervals for each state in seconds
#define RED_TIME 30
#define YELLOW_TIME 5
#define GREEN_TIME 25

// Define the current state of the traffic light
int current_state = RED;

// Define the time remaining for the current state
int time_remaining;

// Function to change the state of the traffic light
void change_state() {
    if (current_state == RED) {
        current_state = YELLOW;
        time_remaining = YELLOW_TIME;
    } else if (current_state == YELLOW) {
        current_state = GREEN;
        time_remaining = GREEN_TIME;
    } else if (current_state == GREEN) {
        current_state = RED;
        time_remaining = RED_TIME;
    }
}

// Function to print the current state of the traffic light
void print_state() {
    if (current_state == RED) {
        printf("Traffic light is red.\n");
    } else if (current_state == YELLOW) {
        printf("Traffic light is yellow.\n");
    } else if (current_state == GREEN) {
        printf("Traffic light is green.\n");
    }
}

// Function to update the time remaining for the current state
void update_time() {
    if (time_remaining > 0) {
        time_remaining--;
    } else {
        change_state();
    }
}

// Main function to simulate the traffic light controller
int main() {
    srand(time(NULL));

    // Initialize the traffic light to red
    current_state = RED;
    time_remaining = RED_TIME;

    while (1) {
        // Print the current state of the traffic light
        print_state();

        // Update the time remaining for the current state
        update_time();

        // Wait for 1 second before updating again
        sleep(1);
    }

    return 0;
}