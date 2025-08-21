//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

const char* stateToString(TrafficLightState state) {
    switch (state) {
        case RED: return "RED";
        case GREEN: return "GREEN";
        case YELLOW: return "YELLOW";
        default: return "UNKNOWN";
    }
}

void displayTrafficLight(TrafficLightState state) {
    printf("Traffic Light State: %s\n", stateToString(state));
    fflush(stdout); // Ensure the output is printed immediately
}

void delay(int seconds) {
    sleep(seconds);
}

void trafficLightController() {
    TrafficLightState currentState = RED;

    while (1) {
        // RED light
        currentState = RED;
        displayTrafficLight(currentState);
        delay(5); // RED for 5 seconds

        // GREEN light
        currentState = GREEN;
        displayTrafficLight(currentState);
        delay(5); // GREEN for 5 seconds

        // YELLOW light
        currentState = YELLOW;
        displayTrafficLight(currentState);
        delay(2); // YELLOW for 2 seconds
    }
}

int main() {
    printf("Starting Traffic Light Controller...\n");
    trafficLightController();
    
    return 0; // This line will never be reached
}