//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // Duration in seconds
} TrafficLight;

void displayTrafficLight(const TrafficLight* light) {
    switch (light->state) {
        case RED:
            printf("\nTraffic Light: RED\n");
            printf("Please stop for %d seconds...\n", light->duration);
            break;
        case GREEN:
            printf("\nTraffic Light: GREEN\n");
            printf("You can go for %d seconds...\n", light->duration);
            break;
        case YELLOW:
            printf("\nTraffic Light: YELLOW\n");
            printf("Caution! Prepare to stop for %d seconds...\n", light->duration);
            break;
    }
    fflush(stdout); // Force output to appear immediately
}

void updateTrafficLightState(TrafficLight* light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 30; // Green for 30 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 5; // Yellow for 5 seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 25; // Red for 25 seconds
            break;
        default:
            printf("Invalid state!\n");
            exit(1);
    }
}

int main() {
    TrafficLight trafficLight;
    trafficLight.state = RED;
    trafficLight.duration = 25; // Starting with RED for 25 seconds

    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to exit the simulation.\n");
    
    while (1) {
        displayTrafficLight(&trafficLight);
        sleep(trafficLight.duration); // Sleep for the duration of the current state
        updateTrafficLightState(&trafficLight);
    }

    return 0;
}