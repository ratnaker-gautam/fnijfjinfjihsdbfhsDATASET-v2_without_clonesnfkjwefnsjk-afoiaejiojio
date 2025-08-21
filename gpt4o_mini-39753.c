//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep()
#include <signal.h> // For signal handling

enum TrafficLight { RED, GREEN, YELLOW }; // State of the traffic light

// Function to display the current state of the traffic light
void displayLight(enum TrafficLight light) {
    switch (light) {
        case RED:
            printf("\n\n\nRED LIGHT: Stop! Wait for the green light.\n");
            break;
        case GREEN:
            printf("\n\n\nGREEN LIGHT: Go! Drive safely.\n");
            break;
        case YELLOW:
            printf("\n\n\nYELLOW LIGHT: Caution! Prepare to stop.\n");
            break;
    }
}

// Signal handler to handle graceful exit
void signalHandler(int signal) {
    printf("\nTraffic light controller terminated. Exiting...\n");
    exit(0);
}

// Function to run the traffic light sequence
void runTrafficLight() {
    while (1) {
        // RED light
        displayLight(RED);
        sleep(5); // Red light for 5 seconds

        // GREEN light
        displayLight(GREEN);
        sleep(5); // Green light for 5 seconds

        // YELLOW light
        displayLight(YELLOW);
        sleep(2); // Yellow light for 2 seconds
    }
}

int main() {
    // Set up signal handling
    signal(SIGINT, signalHandler);

    printf("Traffic Light Controller is running...\n");
    printf("Press Ctrl+C to stop the traffic light controller.\n");

    // Start the traffic light sequence
    runTrafficLight();

    return 0;
}