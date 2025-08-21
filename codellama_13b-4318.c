//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
// Traffic Light Controller
// Written by [Your Name]

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define GREEN 2
#define YELLOW 3

// Define the traffic light states
enum traffic_light_state {
    STATE_RED,
    STATE_GREEN,
    STATE_YELLOW
};

// Define the traffic light state machine
struct traffic_light_machine {
    enum traffic_light_state current_state;
    int delay;
};

// Define the traffic light state functions
void traffic_light_red(struct traffic_light_machine* traffic_light) {
    // Set the traffic light to red
    traffic_light->current_state = STATE_RED;
    printf("Traffic light is now RED\n");
}

void traffic_light_green(struct traffic_light_machine* traffic_light) {
    // Set the traffic light to green
    traffic_light->current_state = STATE_GREEN;
    printf("Traffic light is now GREEN\n");
}

void traffic_light_yellow(struct traffic_light_machine* traffic_light) {
    // Set the traffic light to yellow
    traffic_light->current_state = STATE_YELLOW;
    printf("Traffic light is now YELLOW\n");
}

// Define the traffic light state transitions
void traffic_light_transit(struct traffic_light_machine* traffic_light) {
    // Check the current state
    switch (traffic_light->current_state) {
        case STATE_RED:
            // If the current state is red, transition to green
            traffic_light_green(traffic_light);
            break;
        case STATE_GREEN:
            // If the current state is green, transition to yellow
            traffic_light_yellow(traffic_light);
            break;
        case STATE_YELLOW:
            // If the current state is yellow, transition to red
            traffic_light_red(traffic_light);
            break;
    }
}

int main() {
    // Create a new traffic light machine
    struct traffic_light_machine traffic_light = {
        .current_state = STATE_RED,
        .delay = 5 // 5 seconds
    };

    // Run the traffic light state machine
    while (1) {
        // Print the current state
        printf("Current state: %d\n", traffic_light.current_state);

        // Transit to the next state
        traffic_light_transit(&traffic_light);

        // Wait for the delay
        sleep(traffic_light.delay);
    }

    return 0;
}