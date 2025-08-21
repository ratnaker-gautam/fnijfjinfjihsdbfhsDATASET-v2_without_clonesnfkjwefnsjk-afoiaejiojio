//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // seconds
} TrafficLight;

TrafficLight light;

void changeLight() {
    switch (light.state) {
        case RED:
            light.state = GREEN;
            light.duration = 30; // Green light for 30 seconds
            break;
        case GREEN:
            light.state = YELLOW;
            light.duration = 5;  // Yellow light for 5 seconds
            break;
        case YELLOW:
            light.state = RED;
            light.duration = 30; // Red light for 30 seconds
            break;
    }
}

void displayState() {
    switch (light.state) {
        case RED:
            printf("Traffic Light is RED. Duration: %d seconds\n", light.duration);
            break;
        case GREEN:
            printf("Traffic Light is GREEN. Duration: %d seconds\n", light.duration);
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW. Duration: %d seconds\n", light.duration);
            break;
    }
}

void signalHandler(int signo) {
    if (signo == SIGINT) {
        printf("\nExiting the traffic light controller...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signalHandler);
    
    light.state = RED;
    light.duration = 30; // Initial duration for RED light

    while (true) {
        displayState();
        sleep(light.duration); // Wait for the duration of the current light state
        changeLight();
    }

    return 0;
}