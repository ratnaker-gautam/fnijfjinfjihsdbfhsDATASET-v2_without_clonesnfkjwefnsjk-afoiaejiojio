//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

TrafficLightState currentState = RED;
int isRunning = 1;

void signalHandler(int signal) {
    isRunning = 0;
}

void displayState(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\nTraffic Light: RED\n");
            printf("Stop! Do not cross.\n");
            break;
        case YELLOW:
            printf("\nTraffic Light: YELLOW\n");
            printf("Caution! Prepare to stop.\n");
            break;
        case GREEN:
            printf("\nTraffic Light: GREEN\n");
            printf("Go! You may cross now.\n");
            break;
        default:
            break;
    }
}

void changeState() {
    switch (currentState) {
        case RED:
            currentState = GREEN;
            break;
        case GREEN:
            currentState = YELLOW;
            break;
        case YELLOW:
            currentState = RED;
            break;
        default:
            break;
    }
}

void runTrafficLight() {
    while (isRunning) {
        displayState(currentState);
        switch (currentState) {
            case RED:
                sleep(5); // RED for 5 seconds
                break;
            case GREEN:
                sleep(5); // GREEN for 5 seconds
                break;
            case YELLOW:
                sleep(2); // YELLOW for 2 seconds
                break;
            default:
                break;
        }
        changeState();
    }
    printf("\nTraffic Light Controller stopping...\n");
}

int main() {
    signal(SIGINT, signalHandler); // Handle Ctrl+C gracefully
    printf("Traffic Light Controller Simulation\n");
    
    runTrafficLight();

    return 0;
}