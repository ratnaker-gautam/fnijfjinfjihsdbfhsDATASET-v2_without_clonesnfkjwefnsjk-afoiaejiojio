//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

TrafficLightState currentState;
int runFlag = 1;

void handleSignal(int signal) {
    runFlag = 0; // Update runFlag to stop the loop
}

void displayLight(TrafficLightState state) {
    switch(state) {
        case RED:
            printf("🚦 Red Light: Stop!\n");
            break;
        case GREEN:
            printf("🚦 Green Light: Go!\n");
            break;
        case YELLOW:
            printf("🚦 Yellow Light: Caution!\n");
            break;
        default:
            break;
    }
}

void changeLight() {
    if (currentState == RED) {
        currentState = GREEN;
    } else if (currentState == GREEN) {
        currentState = YELLOW;
    } else if (currentState == YELLOW) {
        currentState = RED;
    }
}

int main() {
    // Initial setup
    currentState = RED;

    // Set up the signal handler
    signal(SIGINT, handleSignal);

    printf("Traffic Light Controller Initialized\n");
    printf("Press Ctrl+C to stop the controller.\n");

    while (runFlag) {
        displayLight(currentState);

        // Delay logic with different durations based on state
        switch(currentState) {
            case RED:
                sleep(3); // Red for 3 seconds
                break;
            case GREEN:
                sleep(5); // Green for 5 seconds
                break;
            case YELLOW:
                sleep(2); // Yellow for 2 seconds
                break;
        }

        changeLight(); // Update the light's state
    }

    printf("Traffic Light Controller Stopped\n");
    return 0;
}