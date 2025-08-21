//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

#define GREEN_DURATION 5 // Duration for green light in seconds
#define YELLOW_DURATION 2 // Duration for yellow light in seconds
#define RED_DURATION 5    // Duration for red light in seconds

typedef enum { RED, YELLOW, GREEN } LightState;

typedef struct {
    LightState currentLight;
    int greenTime;
    int yellowTime;
    int redTime;
} TrafficLight;

void changeLight(TrafficLight *light) {
    switch (light->currentLight) {
        case RED:
            light->currentLight = GREEN;
            printf("Light changed to GREEN.\n");
            sleep(light->greenTime);
            break;
        case GREEN:
            light->currentLight = YELLOW;
            printf("Light changed to YELLOW.\n");
            sleep(light->yellowTime);
            break;
        case YELLOW:
            light->currentLight = RED;
            printf("Light changed to RED.\n");
            sleep(light->redTime);
            break;
    }
}

void signalHandler(int signal) {
    printf("Traffic light controller is shutting down...\n");
    exit(0);
}

void showInstructions() {
    printf("Traffic Light Controller Instructions:\n");
    printf("1. The traffic light cycles through GREEN, YELLOW, and RED.\n");
    printf("2. Press Ctrl+C to stop the simulation at any time.\n");
}

int main() {
    // Set signal handler for graceful termination
    signal(SIGINT, signalHandler);
    
    TrafficLight light;
    light.currentLight = RED; // Initial state
    light.greenTime = GREEN_DURATION;
    light.yellowTime = YELLOW_DURATION;
    light.redTime = RED_DURATION;

    showInstructions();

    while (1) {
        changeLight(&light);
    }

    return 0;
}