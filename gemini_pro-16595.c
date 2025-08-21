//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Declare the enum for the traffic light states
typedef enum {
    RED,
    YELLOW,
    GREEN
} traffic_light_state;

// Declare the struct for the traffic light controller
typedef struct {
    traffic_light_state state;
    int timer;
} traffic_light_controller;

// Function to initialize the traffic light controller
void init_traffic_light_controller(traffic_light_controller *controller) {
    controller->state = RED;
    controller->timer = 0;
}

// Function to update the traffic light controller
void update_traffic_light_controller(traffic_light_controller *controller) {
    // Increment the timer
    controller->timer++;

    // Check if the timer has reached the end of the current state
    if (controller->timer == 5) {
        // Reset the timer
        controller->timer = 0;

        // Advance the state
        switch (controller->state) {
            case RED:
                controller->state = GREEN;
                break;
            case GREEN:
                controller->state = YELLOW;
                break;
            case YELLOW:
                controller->state = RED;
                break;
        }
    }
}

// Function to print the traffic light state
void print_traffic_light_state(traffic_light_controller *controller) {
    switch (controller->state) {
        case RED:
            printf("Red\n");
            break;
        case YELLOW:
            printf("Yellow\n");
            break;
        case GREEN:
            printf("Green\n");
            break;
    }
}

// Main function
int main() {
    // Create a traffic light controller
    traffic_light_controller controller;

    // Initialize the traffic light controller
    init_traffic_light_controller(&controller);

    // Update the traffic light controller 100 times
    for (int i = 0; i < 100; i++) {
        update_traffic_light_controller(&controller);
        print_traffic_light_state(&controller);
    }

    return 0;
}