//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

typedef struct {
    TrafficLightState state;
} TrafficLight;

void displayTrafficLightState(TrafficLight* light) {
    switch(light->state) {
        case RED:
            printf("\033[1;31m[ RED ]\033[0m\n");
            break;
        case GREEN:
            printf("\033[1;32m[ GREEN ]\033[0m\n");
            break;
        case YELLOW:
            printf("\033[1;33m[ YELLOW ]\033[0m\n");
            break;
        case OFF:
            printf("\033[1;30m[ OFF ]\033[0m\n");
            break;
    }
}

void switchToNextState(TrafficLight* light) {
    switch(light->state) {
        case RED:
            light->state = GREEN;
            break;
        case GREEN:
            light->state = YELLOW;
            break;
        case YELLOW:
            light->state = RED;
            break;
        case OFF:
            light->state = RED;  // Reset to RED when OFF
            break;
    }
}

void delay(int seconds) {
    sleep(seconds);
}

void runTrafficLightCycle(TrafficLight* light) {
    while (1) {
        displayTrafficLightState(light);
        switch(light->state) {
            case RED:
                delay(5);  // Red for 5 seconds
                break;
            case GREEN:
                delay(4);  // Green for 4 seconds
                break;
            case YELLOW:
                delay(2);  // Yellow for 2 seconds
                break;
            case OFF:
                delay(1);  // Off for 1 second (consider it standby)
                break;
        }
        switchToNextState(light);
    }
}

int main() {
    srand(time(0));

    TrafficLight intersectionLight;
    intersectionLight.state = RED;  // Start with Red light

    printf("Traffic Light Controller Initialized...\n");
    printf("Press Ctrl+C to stop the simulation.\n");

    runTrafficLightCycle(&intersectionLight);

    return 0;
}