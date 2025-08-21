//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep function

// Enumeration for traffic light states
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Structure to define a traffic light
typedef struct {
    TrafficLightState state;
    int duration; // duration in seconds
} TrafficLight;

// Function to initialize a traffic light
void initTrafficLight(TrafficLight *light, TrafficLightState state, int duration) {
    light->state = state;
    light->duration = duration;
}

// Function to change the traffic light state
void changeLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 60; // green for 60 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 5; // yellow for 5 seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 55; // red for 55 seconds
            break;
    }
}

// Function to display the current state of the traffic light
void displayTrafficLight(TrafficLight *light) {
    const char* stateStrings[] = { "RED", "GREEN", "YELLOW" };
    printf("Traffic Light State: %s (Duration: %d seconds)\n", stateStrings[light->state], light->duration);
}

// Function to simulate the traffic light control
void trafficLightControl() {
    TrafficLight trafficLight;
    initTrafficLight(&trafficLight, RED, 55);

    while (1) {
        displayTrafficLight(&trafficLight);
        sleep(trafficLight.duration);
        changeLightState(&trafficLight);
    }
}

int main() {
    printf("Traffic Light Control Simulation\n");
    trafficLightControl();
    
    return 0;
}