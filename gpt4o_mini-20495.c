//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define traffic light states
typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

// Structure to hold traffic light properties
typedef struct {
    TrafficLightState state;
    int duration; // Duration in seconds
} TrafficLight;

// Function prototypes
void initializeTrafficLight(TrafficLight *light, TrafficLightState initialState, int duration);
void displayLight(TrafficLight light);
void changeLightState(TrafficLight *light);
void runTrafficLight(TrafficLight *light);

#define RED_DURATION 10
#define GREEN_DURATION 15
#define YELLOW_DURATION 5

int main() {
    TrafficLight trafficLight;
    
    // Initialize the traffic light
    initializeTrafficLight(&trafficLight, RED, RED_DURATION);

    // Simulate traffic light control
    while (1) {
        runTrafficLight(&trafficLight);
    }

    return 0;
}

// Initialize traffic light 
void initializeTrafficLight(TrafficLight *light, TrafficLightState initialState, int duration) {
    light->state = initialState;
    light->duration = duration;
}

// Display the current state of the traffic light
void displayLight(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("Traffic Light: RED (Duration: %ds)\n", light.duration);
            break;
        case GREEN:
            printf("Traffic Light: GREEN (Duration: %ds)\n", light.duration);
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW (Duration: %ds)\n", light.duration);
            break;
        case OFF:
            printf("Traffic Light: OFF\n");
            break;
    }
}

// Change the state of the traffic light
void changeLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = GREEN_DURATION;
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = YELLOW_DURATION;
            break;
        case YELLOW:
            light->state = RED;
            light->duration = RED_DURATION;
            break;
        default:
            light->state = OFF;
            light->duration = 0;
    }
}

// Run the traffic light, displaying and waiting for the duration
void runTrafficLight(TrafficLight *light) {
    displayLight(*light);
    sleep(light->duration);
    changeLightState(light);
}