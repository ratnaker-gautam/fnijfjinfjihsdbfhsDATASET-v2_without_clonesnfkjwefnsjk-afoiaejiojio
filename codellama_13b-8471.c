//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
/*
 * Traffic Light Controller
 *
 * Written by: Your Name
 * Date: March 2023
 *
 * This program uses a modular approach to implement a traffic light controller.
 * It uses a separate module for each traffic light, and a central module that
 * controls the flow of traffic.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic lights
typedef enum {
    RED,
    GREEN,
    YELLOW
} light_state_t;

// Define the traffic light module
typedef struct {
    light_state_t state;
    int duration;
} light_module_t;

// Define the traffic light controller module
typedef struct {
    light_module_t lights[3];
    int current_light;
} traffic_light_controller_t;

// Function to initialize the traffic light controller
void init_traffic_light_controller(traffic_light_controller_t *controller) {
    controller->current_light = 0;
    for (int i = 0; i < 3; i++) {
        controller->lights[i].state = RED;
        controller->lights[i].duration = 0;
    }
}

// Function to update the traffic light controller
void update_traffic_light_controller(traffic_light_controller_t *controller) {
    // Get the current light
    light_module_t *current_light = &controller->lights[controller->current_light];

    // Check if the light is in the green state
    if (current_light->state == GREEN) {
        // Check if the light has been green for the required duration
        if (current_light->duration == 10) {
            // Switch to the yellow state
            current_light->state = YELLOW;
            current_light->duration = 0;
        } else {
            // Increment the duration
            current_light->duration++;
        }
    } else if (current_light->state == YELLOW) {
        // Check if the light has been yellow for the required duration
        if (current_light->duration == 2) {
            // Switch to the red state
            current_light->state = RED;
            current_light->duration = 0;
        } else {
            // Increment the duration
            current_light->duration++;
        }
    } else {
        // The light is red, check if it has been red for the required duration
        if (current_light->duration == 10) {
            // Switch to the green state
            current_light->state = GREEN;
            current_light->duration = 0;
        } else {
            // Increment the duration
            current_light->duration++;
        }
    }

    // Check if all lights are in the same state
    int all_same_state = 1;
    for (int i = 0; i < 3; i++) {
        if (controller->lights[i].state != current_light->state) {
            all_same_state = 0;
            break;
        }
    }

    // If all lights are in the same state, move on to the next light
    if (all_same_state) {
        controller->current_light = (controller->current_light + 1) % 3;
    }
}

// Function to print the traffic light controller status
void print_traffic_light_controller_status(traffic_light_controller_t *controller) {
    printf("Current Light: %d\n", controller->current_light);
    for (int i = 0; i < 3; i++) {
        printf("Light %d: %s\n", i + 1, controller->lights[i].state == RED ? "Red" : controller->lights[i].state == GREEN ? "Green" : "Yellow");
    }
}

int main() {
    // Initialize the traffic light controller
    traffic_light_controller_t controller;
    init_traffic_light_controller(&controller);

    // Print the initial status
    print_traffic_light_controller_status(&controller);

    // Update the traffic light controller for 50 times
    for (int i = 0; i < 50; i++) {
        update_traffic_light_controller(&controller);
        print_traffic_light_controller_status(&controller);
    }

    return 0;
}