//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep function

// Define enumerations for Traffic Light Colors
typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightColor;

// Function to display the current status of the traffic light
void displayTrafficLight(TrafficLightColor color) {
    switch (color) {
        case RED:
            printf("\n--- Traffic Light Status ---\n");
            printf("         RED\n");
            printf("----------------------------\n");
            break;
        case YELLOW:
            printf("\n--- Traffic Light Status ---\n");
            printf("       YELLOW\n");
            printf("----------------------------\n");
            break;
        case GREEN:
            printf("\n--- Traffic Light Status ---\n");
            printf("        GREEN\n");
            printf("----------------------------\n");
            break;
    }
}

// Function to run the traffic light controller
void trafficLightController() {
    for (int i = 0; i < 5; i++) { // Iterate to simulate 5 cycles of the traffic light
        // RED Light
        displayTrafficLight(RED);
        printf("Please wait... (RED)\n");
        sleep(5); // Red light for 5 seconds

        // YELLOW Light
        displayTrafficLight(YELLOW);
        printf("Caution! Prepare to stop... (YELLOW)\n");
        sleep(2); // Yellow light for 2 seconds

        // GREEN Light
        displayTrafficLight(GREEN);
        printf("Go! It's safe to pass... (GREEN)\n");
        sleep(5); // Green light for 5 seconds
    }
}

// Main function to execute the traffic light program
int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n\n");

    trafficLightController(); // Start the traffic light controller

    printf("Traffic Light Controller has finished running.\n");
    return 0;
}