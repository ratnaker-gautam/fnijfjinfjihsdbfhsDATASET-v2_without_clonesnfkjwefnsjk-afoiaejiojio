//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// Traffic light states
enum traffic_light_state {
    RED,
    YELLOW,
    GREEN,
    OFF
};

// Traffic light controller data
struct traffic_light_controller {
    enum traffic_light_state state;
    uint32_t time_remaining;
};

// Create a new traffic light controller
struct traffic_light_controller *traffic_light_controller_new(void) {
    struct traffic_light_controller *controller = malloc(sizeof(struct traffic_light_controller));
    if (controller == NULL) {
        return NULL;
    }

    controller->state = RED;
    controller->time_remaining = 10;

    return controller;
}

// Free a traffic light controller
void traffic_light_controller_free(struct traffic_light_controller *controller) {
    if (controller == NULL) {
        return;
    }

    free(controller);
}

// Update the traffic light controller
void traffic_light_controller_update(struct traffic_light_controller *controller) {
    if (controller == NULL) {
        return;
    }

    // Decrement the time remaining
    controller->time_remaining--;

    // Change the state if the time remaining is zero
    if (controller->time_remaining == 0) {
        switch (controller->state) {
        case RED:
            controller->state = GREEN;
            controller->time_remaining = 10;
            break;
        case YELLOW:
            controller->state = RED;
            controller->time_remaining = 10;
            break;
        case GREEN:
            controller->state = YELLOW;
            controller->time_remaining = 2;
            break;
        case OFF:
            // Do nothing
            break;
        }
    }
}

// Get the state of the traffic light
enum traffic_light_state traffic_light_controller_get_state(struct traffic_light_controller *controller) {
    if (controller == NULL) {
        return OFF;
    }

    return controller->state;
}

// Get the time remaining in the current state
uint32_t traffic_light_controller_get_time_remaining(struct traffic_light_controller *controller) {
    if (controller == NULL) {
        return 0;
    }

    return controller->time_remaining;
}

// Main function
int main(void) {
    // Create a new traffic light controller
    struct traffic_light_controller *controller = traffic_light_controller_new();
    if (controller == NULL) {
        fprintf(stderr, "Error: Unable to create traffic light controller\n");
        return EXIT_FAILURE;
    }

    // Update the traffic light controller
    while (1) {
        traffic_light_controller_update(controller);

        // Get the state of the traffic light
        enum traffic_light_state state = traffic_light_controller_get_state(controller);

        // Get the time remaining in the current state
        uint32_t time_remaining = traffic_light_controller_get_time_remaining(controller);

        // Print the state of the traffic light
        printf("State: %s, Time Remaining: %u\n", state == RED ? "RED" : state == YELLOW ? "YELLOW" : state == GREEN ? "GREEN" : "OFF", time_remaining);

        // Sleep for 1 second
        sleep(1);
    }

    // Free the traffic light controller
    traffic_light_controller_free(controller);

    return EXIT_SUCCESS;
}