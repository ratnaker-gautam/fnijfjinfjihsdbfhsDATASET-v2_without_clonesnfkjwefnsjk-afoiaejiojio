//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_DURATION 5
#define GREEN_DURATION 5
#define YELLOW_DURATION 2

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
    printf("Current Traffic Light: %s\n", stateToString(state));
}

void sleepForDuration(int duration) {
    for (int i = duration; i > 0; i--) {
        printf("%d seconds left...\n", i);
        sleep(1);
    }
}

void trafficLightController() {
    TrafficLightState currentState = RED;
    while (1) {
        switch (currentState) {
            case RED:
                displayTrafficLight(RED);
                sleepForDuration(RED_DURATION);
                currentState = GREEN;
                break;
            case GREEN:
                displayTrafficLight(GREEN);
                sleepForDuration(GREEN_DURATION);
                currentState = YELLOW;
                break;
            case YELLOW:
                displayTrafficLight(YELLOW);
                sleepForDuration(YELLOW_DURATION);
                currentState = RED;
                break;
        }
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press 'r' to reset the timer and restart the cycle.\n");

    // Initialization
    trafficLightController();

    return 0;
}