//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum { RED, GREEN, YELLOW } TrafficLightState;
typedef enum { MAIN, SIDE } LightPosition;

typedef struct {
    TrafficLightState current_state;
    int duration; // Duration for which the light stays in the current state
} TrafficLight;

TrafficLight mainLight;
TrafficLight sideLight;

void initializeLights() {
    mainLight.current_state = RED;
    mainLight.duration = 15; // 15 seconds for Red light initially

    sideLight.current_state = GREEN;
    sideLight.duration = 10; // 10 seconds for Green light initially
}

void printLightStatus() {
    printf("Main Light: ");
    switch (mainLight.current_state) {
        case RED: printf("RED"); break;
        case GREEN: printf("GREEN"); break;
        case YELLOW: printf("YELLOW"); break;
    }
    printf(" (Duration: %d sec)\n", mainLight.duration);

    printf("Side Light: ");
    switch (sideLight.current_state) {
        case RED: printf("RED"); break;
        case GREEN: printf("GREEN"); break;
        case YELLOW: printf("YELLOW"); break;
    }
    printf(" (Duration: %d sec)\n", sideLight.duration);
}

void switchLights() {
    if (mainLight.current_state == RED) {
        mainLight.current_state = GREEN;
        mainLight.duration = 15; // Main light green for 15 seconds
        sideLight.current_state = RED;
        sideLight.duration = 10; // Side light red
    } else if (mainLight.current_state == GREEN) {
        mainLight.current_state = YELLOW;
        mainLight.duration = 5; // Yellow light for 5 seconds
    } else if (mainLight.current_state == YELLOW) {
        mainLight.current_state = RED;
        mainLight.duration = 15; // Switch back to Red
        sideLight.current_state = GREEN;
        sideLight.duration = 10; // Side light green for 10 seconds
    }
}

void handleSignal(int sig) {
    printf("\nShutting down the traffic light controller...\n");
    exit(0);
}

int main() {
    signal(SIGINT, handleSignal); // Graceful shutdown on Ctrl+C

    initializeLights();

    while (1) {
        printLightStatus();

        // Simulate the duration for the current light state
        sleep(mainLight.duration); // Sleep for the main light's duration

        // Update traffic lights
        switchLights();
    }

    return 0;
}