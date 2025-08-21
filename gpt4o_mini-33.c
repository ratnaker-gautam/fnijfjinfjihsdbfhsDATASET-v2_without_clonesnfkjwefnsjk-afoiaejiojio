//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep() function
#include <signal.h> // For handling interrupts

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

TrafficLightState currentLightState = RED;
int running = 1;

void handle_signal(int signal) {
    if (signal == SIGINT) {
        running = 0; // Set running to false on Ctrl+C
    }
}

void printTrafficLightState(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\n---- RED LIGHT ----\n");
            break;
        case GREEN:
            printf("\n---- GREEN LIGHT ----\n");
            break;
        case YELLOW:
            printf("\n---- YELLOW LIGHT ----\n");
            break;
    }
    printf("--------------------\n");
}

void changeLightState() {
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

void simulateTrafficLight() {
    while (running) {
        printTrafficLightState(currentLightState);
        switch (currentLightState) {
            case RED:
                sleep(5); // Red light for 5 seconds
                break;
            case GREEN:
                sleep(3); // Green light for 3 seconds
                break;
            case YELLOW:
                sleep(2); // Yellow light for 2 seconds
                break;
        }
        changeLightState();
    }
}

int main() {
    signal(SIGINT, handle_signal); // Register signal handler for Ctrl+C
    printf("Traffic Light Controller Simulation\n");
    
    simulateTrafficLight();

    printf("Traffic light simulation ended. Exiting...\n");
    return 0;
}