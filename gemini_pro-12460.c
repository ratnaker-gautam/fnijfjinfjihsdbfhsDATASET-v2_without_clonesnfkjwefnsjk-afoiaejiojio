//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the traffic light states
#define RED     0
#define YELLOW  1
#define GREEN   2

// Define the traffic light colors
#define RED_COLOR    "\033[1;31m"
#define YELLOW_COLOR "\033[1;33m"
#define GREEN_COLOR  "\033[1;32m"
#define RESET_COLOR  "\033[0m"

// Define the traffic light duration
#define RED_DURATION    10
#define YELLOW_DURATION  5
#define GREEN_DURATION   15

// Main function
int main() {
    // Initialize the traffic light state
    int state = RED;

    // Loop forever
    while (1) {
        // Display the traffic light
        switch (state) {
            case RED:
                printf("%s  O  %s\n", RED_COLOR, RESET_COLOR);
                printf("%s  O  %s\n", RED_COLOR, RESET_COLOR);
                printf("%s  O  %s\n\n", RED_COLOR, RESET_COLOR);
                break;
            case YELLOW:
                printf("%s  O  %s\n", YELLOW_COLOR, RESET_COLOR);
                printf("%s  O  %s\n", YELLOW_COLOR, RESET_COLOR);
                printf("%s  O  %s\n\n", RED_COLOR, RESET_COLOR);
                break;
            case GREEN:
                printf("%s  O  %s\n", RESET_COLOR, GREEN_COLOR);
                printf("%s  O  %s\n", RESET_COLOR, GREEN_COLOR);
                printf("%s  O  %s\n\n", RED_COLOR, RESET_COLOR);
                break;
        }

        // Sleep for the specified duration
        switch (state) {
            case RED:
                sleep(RED_DURATION);
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                break;
        }

        // Update the traffic light state
        state = (state + 1) % 3;
    }

    return 0;
}