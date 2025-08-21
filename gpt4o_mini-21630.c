//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

// Define the traffic light states
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Traffic light configuration
typedef struct {
    TrafficLightState state;
    int duration; // duration of the state in seconds
} TrafficLight;

// Function prototypes
void initializeTrafficLight(TrafficLight *light);
void changeLightState(TrafficLight *light);
void signalHandler(int signal);
void startTrafficLight(TrafficLight *light);
void printLightState(TrafficLight *light);

volatile bool running = true;

int main() {
    // Create and initialize a Traffic Light
    TrafficLight trafficLight;
    initializeTrafficLight(&trafficLight);

    // Set up signal handling for graceful termination
    signal(SIGINT, signalHandler);

    // Start the traffic light controller
    startTrafficLight(&trafficLight);

    return 0;
}

void initializeTrafficLight(TrafficLight *light) {
    light->state = RED; // Initialize to RED
    light->duration = 5; // Default duration for RED
}

void changeLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 5; // Set duration for GREEN
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 2; // Set duration for YELLOW
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 5; // Set duration for RED
            break;
    }
}

void signalHandler(int signal) {
    running = false; // Set running to false to exit the loop
}

void startTrafficLight(TrafficLight *light) {
    while (running) {
        printLightState(light);
        sleep(light->duration);
        changeLightState(light);
    }
    printf("\nTraffic light controller has been stopped.\n");
}

void printLightState(TrafficLight *light) {
    const char* stateNames[] = {"RED", "GREEN", "YELLOW"};
    printf("Current Light: %s | Duration: %d seconds\n", stateNames[light->state], light->duration);
}