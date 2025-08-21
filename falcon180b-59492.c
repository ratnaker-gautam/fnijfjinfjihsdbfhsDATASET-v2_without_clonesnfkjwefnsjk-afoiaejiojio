//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the duration of each light
#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15

// Define the number of cycles
#define NUM_CYCLES 10

// Define the lights
#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

int main() {
    int currentLight = RED_LIGHT;
    int numCycles = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the desired number of cycles is reached
    while (numCycles < NUM_CYCLES) {
        // Randomly choose the duration of the next light
        int duration = rand() % (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION) + 1;

        // Determine the next light based on the current light and duration
        if (currentLight == RED_LIGHT) {
            if (duration <= RED_LIGHT_DURATION) {
                currentLight = YELLOW_LIGHT;
            } else {
                currentLight = GREEN_LIGHT;
            }
        } else if (currentLight == YELLOW_LIGHT) {
            if (duration <= YELLOW_LIGHT_DURATION) {
                currentLight = RED_LIGHT;
            } else {
                currentLight = GREEN_LIGHT;
            }
        } else {
            if (duration <= GREEN_LIGHT_DURATION) {
                currentLight = YELLOW_LIGHT;
            } else {
                currentLight = RED_LIGHT;
            }
        }

        // Print the current light and duration
        printf("Current light: %d\n", currentLight);
        printf("Duration: %d seconds\n", duration);

        // Wait for the duration of the light
        sleep(duration);

        // Increment the number of cycles
        numCycles++;
    }

    return 0;
}