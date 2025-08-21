//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // for sleep function
#include <signal.h>  // for signal handling

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

TrafficLightState currentLight;
int running = 1;

void signalHandler(int signal) {
    if (signal == SIGINT) {
        running = 0;
        printf("\nShutting down the Traffic Light Controller...\n");
    }
}

void displayTrafficLight(TrafficLightState light) {
    switch (light) {
        case RED:
            printf("Traffic Light: RED\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            break;
    }
}

void trafficLightCycle() {
    while (running) {
        // RED light
        currentLight = RED;
        displayTrafficLight(currentLight);
        for (int i = 5; i > 0; i--) {
            printf("Time remaining: %d seconds...\n", i);
            sleep(1);
        }

        // GREEN light
        currentLight = GREEN;
        displayTrafficLight(currentLight);
        for (int i = 5; i > 0; i--) {
            printf("Time remaining: %d seconds...\n", i);
            sleep(1);
        }

        // YELLOW light
        currentLight = YELLOW;
        displayTrafficLight(currentLight);
        for (int i = 3; i > 0; i--) {
            printf("Time remaining: %d seconds...\n", i);
            sleep(1);
        }

        printf("\n\n");
    }
}

int main() {
    // Set up signal handling for graceful shutdown
    signal(SIGINT, signalHandler);

    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n\n");

    // Initialize the traffic light state
    currentLight = RED;

    // Start the traffic light cycle
    trafficLightCycle();

    printf("Traffic Light Controller has stopped.\n");
    return 0;
}