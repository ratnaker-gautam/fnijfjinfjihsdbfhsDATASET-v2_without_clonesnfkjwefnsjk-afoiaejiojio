//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

void displayTrafficLight(TrafficLightState state) {
    switch(state) {
        case RED:
            printf("Traffic Light: RED\n");
            printf("  (Stop)\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            printf("  (Prepare to stop)\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            printf("  (Go)\n");
            break;
    }
}

void changeLight(TrafficLightState *currentState) {
    switch(*currentState) {
        case RED:
            *currentState = GREEN;
            break;
        case GREEN:
            *currentState = YELLOW;
            break;
        case YELLOW:
            *currentState = RED;
            break;
    }
}

void trafficLightController() {
    TrafficLightState currentState = RED;

    while(1) {
        displayTrafficLight(currentState);
        
        // Light duration based on state
        switch(currentState) {
            case RED:
                sleep(5); // Red lasts for 5 seconds
                break;
            case GREEN:
                sleep(5); // Green lasts for 5 seconds
                break;
            case YELLOW:
                sleep(2); // Yellow lasts for 2 seconds
                break;
        }

        // Change to the next light
        changeLight(&currentState);
        printf("\n\n");
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n\n");
    
    trafficLightController();

    return 0;
}