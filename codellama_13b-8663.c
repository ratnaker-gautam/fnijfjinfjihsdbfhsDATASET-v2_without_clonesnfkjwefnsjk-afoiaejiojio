//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
/*
 * Traffic Light Controller
 *
 * Author: [Your Name]
 * Date:   [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 4
#define MAX_INTERVAL 10

// Define the different states of the traffic lights
enum TrafficLightState {
    RED,
    YELLOW,
    GREEN
};

// Define the traffic light structure
struct TrafficLight {
    enum TrafficLightState state;
    int interval;
};

// Function to initialize the traffic light structure
void initTrafficLight(struct TrafficLight *light) {
    light->state = RED;
    light->interval = 0;
}

// Function to update the traffic light state
void updateTrafficLight(struct TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = YELLOW;
            light->interval = rand() % MAX_INTERVAL;
            break;
        case YELLOW:
            light->state = GREEN;
            light->interval = rand() % MAX_INTERVAL;
            break;
        case GREEN:
            light->state = RED;
            light->interval = rand() % MAX_INTERVAL;
            break;
    }
}

// Function to print the traffic light state
void printTrafficLight(struct TrafficLight *light) {
    switch (light->state) {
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

int main() {
    // Initialize the traffic lights
    struct TrafficLight lights[NUM_LIGHTS];
    for (int i = 0; i < NUM_LIGHTS; i++) {
        initTrafficLight(&lights[i]);
    }

    // Update the traffic lights and print their states
    for (int i = 0; i < NUM_LIGHTS; i++) {
        updateTrafficLight(&lights[i]);
        printTrafficLight(&lights[i]);
    }

    return 0;
}