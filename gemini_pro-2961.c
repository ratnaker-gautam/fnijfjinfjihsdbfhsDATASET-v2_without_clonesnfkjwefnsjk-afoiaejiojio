//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light timings
#define RED_TIME 5
#define YELLOW_TIME 2
#define GREEN_TIME 10

// Get a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the traffic light state
    int state = RED;

    // Main loop
    while (1) {
        // Display the current traffic light state
        switch (state) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
        }

        // Wait for the current state to end
        sleep(rand_range(RED_TIME, YELLOW_TIME));

        // Transition to the next state
        state = (state + 1) % 3;
    }

    return 0;
}