//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define traffic light states
typedef enum { RED, GREEN, YELLOW } TrafficLightState;

// Function prototypes
void displayTrafficLight(TrafficLightState state);
void sleepFor(int seconds);

int main() {
    TrafficLightState currentState = RED;

    while (1) {
        // Change states in a sequence
        switch (currentState) {
            case RED:
                displayTrafficLight(RED);
                sleepFor(5); // Red light duration
                currentState = GREEN;
                break;

            case GREEN:
                displayTrafficLight(GREEN);
                sleepFor(5); // Green light duration
                currentState = YELLOW;
                break;

            case YELLOW:
                displayTrafficLight(YELLOW);
                sleepFor(2); // Yellow light duration
                currentState = RED;
                break;

            default:
                // Reset to RED in case of an invalid state
                currentState = RED;
                break;
        }
    }

    return 0;
}

void displayTrafficLight(TrafficLightState state) {
    // Clear screen for a fresh display
    printf("\033[H\033[J");

    // Display traffic light based on the current state
    switch (state) {
        case RED:
            printf("    +-----+\n");
            printf("    |     |\n");
            printf("    |  R  |\n");
            printf("    |     |\n");
            printf("    +-----+\n");
            printf("    |  @  |\n");
            printf("    +-----+\n");
            printf("\n--- STOP ---\n");
            break;

        case GREEN:
            printf("    +-----+\n");
            printf("    |     |\n");
            printf("    |     |\n");
            printf("    |  G  |\n");
            printf("    +-----+\n");
            printf("    |  @  |\n");
            printf("    +-----+\n");
            printf("\n-- GO --\n");
            break;

        case YELLOW:
            printf("    +-----+\n");
            printf("    |     |\n");
            printf("    |  Y  |\n");
            printf("    |     |\n");
            printf("    +-----+\n");
            printf("    |  @  |\n");
            printf("    +-----+\n");
            printf("\n-- READY --\n");
            break;
    }
}

void sleepFor(int seconds) {
    // Sleep for the specified number of seconds
    sleep(seconds);
}