//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize traffic light states
    int state = RED;

    // Loop until user presses 'q'
    while (1) {
        // Generate random number between 1 and 10
        int randNum = rand() % 10 + 1;

        // Check if state is red
        if (state == RED) {
            // If random number is 1, change to yellow
            if (randNum == 1) {
                state = YELLOW;
            }
            // If random number is not 1, change to green
            else {
                state = GREEN;
            }
        }
        // Check if state is yellow
        else if (state == YELLOW) {
            // If random number is 1, change to green
            if (randNum == 1) {
                state = GREEN;
            }
            // If random number is not 1, change to red
            else {
                state = RED;
            }
        }
        // Check if state is green
        else if (state == GREEN) {
            // If random number is 1, change to red
            if (randNum == 1) {
                state = RED;
            }
            // If random number is not 1, change to yellow
            else {
                state = YELLOW;
            }
        }

        // Output current state
        printf("State: %d\n", state);

        // Wait for user input
        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}