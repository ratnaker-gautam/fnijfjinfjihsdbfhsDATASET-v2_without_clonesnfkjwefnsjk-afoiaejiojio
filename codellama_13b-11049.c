//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
// Traffic Light Controller

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the states of the traffic light
enum TrafficLightState {
    RED,
    YELLOW,
    GREEN
};

// Define the traffic light controller
struct TrafficLightController {
    enum TrafficLightState state;
    int duration;
    int cycle;
    int count;
};

// Initialize the traffic light controller
void initTrafficLightController(struct TrafficLightController *controller, enum TrafficLightState state, int duration, int cycle) {
    controller->state = state;
    controller->duration = duration;
    controller->cycle = cycle;
    controller->count = 0;
}

// Update the traffic light controller
void updateTrafficLightController(struct TrafficLightController *controller) {
    // Update the current state based on the cycle
    if (controller->count >= controller->cycle) {
        controller->count = 0;
        controller->state = (controller->state + 1) % 3;
    }

    // Update the duration based on the current state
    if (controller->state == RED) {
        controller->duration = 30;
    } else if (controller->state == YELLOW) {
        controller->duration = 5;
    } else if (controller->state == GREEN) {
        controller->duration = 30;
    }

    // Increment the count
    controller->count++;
}

// Print the current state of the traffic light
void printTrafficLightState(struct TrafficLightController *controller) {
    if (controller->state == RED) {
        printf("RED\n");
    } else if (controller->state == YELLOW) {
        printf("YELLOW\n");
    } else if (controller->state == GREEN) {
        printf("GREEN\n");
    }
}

int main() {
    // Initialize the traffic light controller
    struct TrafficLightController controller;
    initTrafficLightController(&controller, RED, 30, 100);

    // Loop until the user presses enter
    char input;
    while ((input = getchar()) != '\n') {
        // Update the traffic light controller
        updateTrafficLightController(&controller);

        // Print the current state of the traffic light
        printTrafficLightState(&controller);
    }

    return 0;
}