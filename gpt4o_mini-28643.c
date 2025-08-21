//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <unistd.h>
#include <signal.h>

// Function prototypes
void setGreen();
void setYellow();
void setRed();
void signalHandler(int signum);

// Define traffic light states
typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

TrafficLightState currentState = RED;

// Main function
int main() {
    // Register signal handler for graceful termination
    signal(SIGINT, signalHandler);

    while (1) {
        // Set the traffic light to GREEN
        setGreen();
        sleep(5);

        // Shift to YELLOW
        setYellow();
        sleep(2);
        
        // Shift to RED
        setRed();
        sleep(5);
    }
    return 0;
}

// Function to simulate the green light
void setGreen() {
    currentState = GREEN;
    printf("Traffic Light: GREEN - Cars are allowed to go!\n");
}

// Function to simulate the yellow light
void setYellow() {
    currentState = YELLOW;
    printf("Traffic Light: YELLOW - Caution! Prepare to stop!\n");
}

// Function to simulate the red light
void setRed() {
    currentState = RED;
    printf("Traffic Light: RED - Stop! Wait for the green light!\n");
}

// Signal handler to catch interrupt signal and gracefully exit
void signalHandler(int signum) {
    printf("\nTraffic light simulation stopped. Exiting...\n");
    exit(0);
}