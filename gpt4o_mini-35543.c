//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF,
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    unsigned int duration; // in seconds
} TrafficLight;

void initializeTrafficLight(TrafficLight* light, TrafficLightState initialState, unsigned int duration) {
    light->state = initialState;
    light->duration = duration;
}

void displayTrafficLightState(const TrafficLight* light) {
    switch (light->state) {
        case RED:
            printf("Current State: RED\n");
            break;
        case GREEN:
            printf("Current State: GREEN\n");
            break;
        case YELLOW:
            printf("Current State: YELLOW\n");
            break;
        case OFF:
            printf("Traffic Light is OFF\n");
            break;
        default:
            printf("Unknown State\n");
    }
}

void changeTrafficLightState(TrafficLight* light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 60; // Green for 60 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 5; // Yellow for 5 seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 60; // Red for 60 seconds
            break;
        case OFF:
        default:
            light->state = RED;
            light->duration = 60; // Default to RED if OFF
            break;
    }
}

void runTrafficLightController(TrafficLight* light) {
    for (int i = 0; i < 10; i++) { // Run the traffic light cycle 10 times
        displayTrafficLightState(light);
        sleep(light->duration);
        changeTrafficLightState(light);
    }
}

int main() {
    TrafficLight trafficLight;

    // Initialize the traffic light with RED state and duration of 60 seconds
    initializeTrafficLight(&trafficLight, RED, 60);
    
    // Start the traffic light controller
    printf("Starting Traffic Light Controller...\n");
    runTrafficLightController(&trafficLight);

    printf("Traffic Light Controller has finished its cycles.\n");
    return 0;
}