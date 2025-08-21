//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration;  // Duration for which the light stays in current state
} TrafficLight;

void initializeTrafficLight(TrafficLight *light) {
    light->state = RED;
    light->duration = 10;  // Initialize with the duration of the RED light
}

void switchLight(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 15;  // GREEN light duration
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 5;   // YELLOW light duration
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 10;  // RED light duration
            break;
    }
}

void displayLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            printf("Traffic Light is RED for %d seconds.\n", light->duration);
            break;
        case GREEN:
            printf("Traffic Light is GREEN for %d seconds.\n", light->duration);
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW for %d seconds.\n", light->duration);
            break;
    }
}

void runTrafficLightSimulation() {
    TrafficLight trafficLight;
    initializeTrafficLight(&trafficLight);

    while (true) {
        displayLightState(&trafficLight);
        sleep(trafficLight.duration);
        switchLight(&trafficLight);
    }
}

int main() {
    printf("Traffic Light Simulation Started.\n");
    runTrafficLightSimulation();
    return 0;  
}