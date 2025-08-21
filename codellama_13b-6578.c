//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
// Traffic Light Controller Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED 1
#define GREEN 2
#define YELLOW 3

// Define the duration of each state
#define RED_DURATION 5
#define GREEN_DURATION 10
#define YELLOW_DURATION 2

// Define the traffic light structure
struct traffic_light {
    int state;
    int duration;
    int start_time;
};

// Define the traffic light controller function
void traffic_light_controller(struct traffic_light* traffic_light) {
    // Check if the traffic light is currently red
    if (traffic_light->state == RED) {
        // Check if the red duration has elapsed
        if (traffic_light->duration == RED_DURATION) {
            // Change the state to green
            traffic_light->state = GREEN;
            traffic_light->duration = GREEN_DURATION;
        } else {
            // Decrement the duration
            traffic_light->duration--;
        }
    } else if (traffic_light->state == GREEN) {
        // Check if the green duration has elapsed
        if (traffic_light->duration == GREEN_DURATION) {
            // Change the state to yellow
            traffic_light->state = YELLOW;
            traffic_light->duration = YELLOW_DURATION;
        } else {
            // Decrement the duration
            traffic_light->duration--;
        }
    } else if (traffic_light->state == YELLOW) {
        // Check if the yellow duration has elapsed
        if (traffic_light->duration == YELLOW_DURATION) {
            // Change the state to red
            traffic_light->state = RED;
            traffic_light->duration = RED_DURATION;
        } else {
            // Decrement the duration
            traffic_light->duration--;
        }
    }
}

// Define the main function
int main() {
    // Initialize the traffic light structure
    struct traffic_light traffic_light = {RED, RED_DURATION, 0};

    // Run the traffic light controller
    traffic_light_controller(&traffic_light);

    // Print the current state of the traffic light
    printf("The traffic light is currently %s\n", traffic_light.state == RED ? "red" : "green");

    // Return success
    return 0;
}