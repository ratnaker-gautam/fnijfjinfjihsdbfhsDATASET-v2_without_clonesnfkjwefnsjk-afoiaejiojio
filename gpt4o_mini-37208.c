//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

const char *stateToString(TrafficLightState state) {
    switch (state) {
        case RED: return "Red";
        case GREEN: return "Green";
        case YELLOW: return "Yellow";
        default: return "";
    }
}

TrafficLightState currentLightState = RED;
int running = 1;

void signalHandler(int sig) {
    running = 0;
    printf("\nTraffic Light Controller is shutting down...\n");
}

void changeTrafficLight() {
    switch (currentLightState) {
        case RED:
            currentLightState = GREEN;
            break;
        case GREEN:
            currentLightState = YELLOW;
            break;
        case YELLOW:
            currentLightState = RED;
            break;
    }
}

void displayTrafficLight() {
    printf("\rCurrent Traffic Light: %s   ", stateToString(currentLightState));
    fflush(stdout);
}

void initializeTrafficLight() {
    currentLightState = RED;
    signal(SIGINT, signalHandler);
}

int main() {
    int duration = 5; // duration for each light in seconds
    
    initializeTrafficLight();
    
    printf("Starting Traffic Light Controller...\n");
    
    while (running) {
        displayTrafficLight();
        sleep(duration);
        changeTrafficLight();
    }
    
    return 0;
}