//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define states for the traffic light
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Traffic light controller structure
typedef struct {
    TrafficLightState state;
    int redDuration;
    int greenDuration;
    int yellowDuration;
} TrafficLightController;

// Function to initialize the traffic light
void initializeTrafficLight(TrafficLightController *tlc) {
    tlc->state = RED;
    tlc->redDuration = 10;     // Duration for RED light in seconds
    tlc->greenDuration = 10;   // Duration for GREEN light in seconds
    tlc->yellowDuration = 5;   // Duration for YELLOW light in seconds
}

// Function to display the current light state
void displayLightState(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\033[1;31mRED\033[0m\n");
            break;
        case GREEN:
            printf("\033[1;32mGREEN\033[0m\n");
            break;
        case YELLOW:
            printf("\033[1;33mYELLOW\033[0m\n");
            break;
    }
}

// Function to change the traffic light state
void changeLightState(TrafficLightController *tlc) {
    switch (tlc->state) {
        case RED:
            tlc->state = GREEN;
            break;
        case GREEN:
            tlc->state = YELLOW;
            break;
        case YELLOW:
            tlc->state = RED;
            break;
    }
}

// Signal handler for interruption
void handleSignal(int sig) {
    printf("\nTraffic Controller Shutting Down...\n");
    exit(0);
}

// Main function
int main() {
    TrafficLightController tlc;
    initializeTrafficLight(&tlc);

    // Set up signal handling for graceful shutdown
    signal(SIGINT, handleSignal);

    // Main loop to control the traffic light
    while (1) {
        // Display the current state
        displayLightState(tlc.state);

        // Determine duration for the current state
        int duration = 0;
        switch (tlc.state) {
            case RED:
                duration = tlc.redDuration;
                break;
            case GREEN:
                duration = tlc.greenDuration;
                break;
            case YELLOW:
                duration = tlc.yellowDuration;
                break;
        }

        // Wait for the specified duration
        sleep(duration);

        // Change light state
        changeLightState(&tlc);
    }

    return 0;
}