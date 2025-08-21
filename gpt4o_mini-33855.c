//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // For sleep function
#include <stdbool.h>

// Define the traffic light states
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Define the pedestrian light states
typedef enum {
    WALK,
    DONT_WALK
} PedestrianLightState;

// Structure to hold the traffic controller's state
typedef struct {
    TrafficLightState carLight;
    PedestrianLightState pedestrianLight;
    int greenDuration;
    int yellowDuration;
    int redDuration;
} TrafficController;

// Function prototypes
void initializeTrafficController(TrafficController *controller);
void updateTrafficLights(TrafficController *controller);
void displayLights(const TrafficController *controller);
void simulateTrafficLight(TrafficController *controller);

int main() {
    TrafficController controller;
    initializeTrafficController(&controller);
    while (true) {
        simulateTrafficLight(&controller);
    }
    return 0;
}

// Initialize the traffic controller settings
void initializeTrafficController(TrafficController *controller) {
    controller->carLight = RED;
    controller->pedestrianLight = DONT_WALK;
    controller->greenDuration = 10;  // 10 seconds for green light
    controller->yellowDuration = 3;   // 3 seconds for yellow light
    controller->redDuration = 10;      // 10 seconds for red light
}

// Update the light states based on the current state
void updateTrafficLights(TrafficController *controller) {
    switch (controller->carLight) {
        case RED:
            controller->carLight = GREEN;
            controller->pedestrianLight = DONT_WALK;
            break;
        case GREEN:
            controller->carLight = YELLOW;
            break;
        case YELLOW:
            controller->carLight = RED;
            controller->pedestrianLight = WALK;
            break;
    }
}

// Display the current status of the traffic lights
void displayLights(const TrafficController *controller) {
    switch (controller->carLight) {
        case RED:
            printf("Traffic Light: RED | Pedestrian Light: %s\n", controller->pedestrianLight == WALK ? "WALK" : "DON'T WALK");
            break;
        case GREEN:
            printf("Traffic Light: GREEN | Pedestrian Light: DON'T WALK\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW | Pedestrian Light: DON'T WALK\n");
            break;
    }
}

// Simulate the traffic light operation
void simulateTrafficLight(TrafficController *controller) {
    int duration = 0;

    switch (controller->carLight) {
        case RED:
            duration = controller->redDuration;
            break;
        case GREEN:
            duration = controller->greenDuration;
            break;
        case YELLOW:
            duration = controller->yellowDuration;
            break;
    }

    displayLights(controller);
    sleep(duration);  // Wait for the duration of the light

    updateTrafficLights(controller);
}