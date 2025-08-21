//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

// Define Traffic Light States
typedef enum { RED, YELLOW, GREEN } TrafficLightState;

// Function Prototypes
void initTrafficLight();
void changeTrafficLight();
void signalHandler(int signal);

// Global Variables
volatile sig_atomic_t running = 1;
TrafficLightState currentLight;

int main() {
    // Set up a signal handler for graceful termination
    signal(SIGINT, signalHandler);
    
    // Initialize the traffic light
    initTrafficLight();
    
    // Infinitely loop until signal received
    while (running) {
        changeTrafficLight();
        sleep(1);
    }
    
    printf("Traffic light controller shutting down!\n");
    return 0;
}

// Initialize the Traffic Light to RED
void initTrafficLight() {
    currentLight = RED;
    printf("Traffic light initialized to RED!\n");
}

// Change the Traffic Light State
void changeTrafficLight() {
    switch (currentLight) {
        case RED:
            printf("STOP! The light is RED!\n");
            sleep(5); // Red Light Duration
            currentLight = GREEN;
            printf("Green light ON! You may GO!\n");
            break;
        case GREEN:
            printf("GO! The light is GREEN!\n");
            sleep(5); // Green Light Duration
            currentLight = YELLOW;
            printf("Caution! The light is YELLOW!\n");
            break;
        case YELLOW:
            printf("The light is YELLOW! Prepare to STOP!\n");
            sleep(2); // Yellow Light Duration
            currentLight = RED;
            break;
        default:
            printf("Unexpected state!\n");
            exit(EXIT_FAILURE);
    }
}

// Signal handler function to handle CTRL+C interruptions
void signalHandler(int signal) {
    running = 0;
}