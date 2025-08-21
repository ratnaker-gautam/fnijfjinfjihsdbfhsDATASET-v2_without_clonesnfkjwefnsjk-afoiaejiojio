//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_DURATION 5
#define GREEN_DURATION 5
#define YELLOW_DURATION 2

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

TrafficLightState currentState = OFF;
bool running = true;

void signal_handler(int signal) {
    running = false;
}

void displayLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\033[0;31m"); // Set text color to red
            printf("   RED   \n");
            printf("\033[0m"); // Reset text color
            break;
        case GREEN:
            printf("\033[0;32m"); // Set text color to green
            printf("  GREEN  \n");
            printf("\033[0m"); // Reset text color
            break;
        case YELLOW:
            printf("\033[0;33m"); // Set text color to yellow
            printf(" YELLOW  \n");
            printf("\033[0m"); // Reset text color
            break;
        case OFF:
            printf("  OFF    \n");
            break;
        default:
            break;
    }
}

void changeTrafficLight() {
    switch (currentState) {
        case OFF:
            // Transition from OFF to RED
            currentState = RED;
            break;
        case RED:
            // Transition from RED to GREEN
            currentState = GREEN;
            break;
        case GREEN:
            // Transition from GREEN to YELLOW
            currentState = YELLOW;
            break;
        case YELLOW:
            // Transition from YELLOW to RED
            currentState = RED;
            break;
        default:
            break;
    }
}

void runTrafficLightController() {
    while (running) {
        displayLight(currentState);

        switch (currentState) {
            case RED:
                sleep(RED_DURATION);
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                break;
            case OFF:
            default:
                break;
        }
        
        changeTrafficLight();
    }
}

int main() {
    signal(SIGINT, signal_handler); // Catch Ctrl+C to stop the program

    currentState = RED; // Initialize to RED state
    printf("Traffic Light Controller Starting...\n");
    printf("Press Ctrl+C to stop the program.\n");

    runTrafficLightController();

    printf("Traffic Light Controller Stopped.\n");
    return 0;
}