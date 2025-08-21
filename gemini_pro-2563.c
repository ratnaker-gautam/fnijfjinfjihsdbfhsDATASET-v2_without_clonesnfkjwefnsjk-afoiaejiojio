//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 3

int main() {
    // Initialize the traffic light states
    int lights[NUM_LIGHTS] = {0, 0, 0};

    // Initialize the random number generator
    srand(time(NULL));

    // Main loop
    while (1) {
        // Update the traffic light states
        for (int i = 0; i < NUM_LIGHTS; i++) {
            // If the light is green, turn it yellow
            if (lights[i] == 1) {
                lights[i] = 2;
            }
            // If the light is yellow, turn it red
            else if (lights[i] == 2) {
                lights[i] = 3;
            }
            // If the light is red, turn it green
            else {
                lights[i] = 1;
            }
        }

        // Print the traffic light states
        for (int i = 0; i < NUM_LIGHTS; i++) {
            switch (lights[i]) {
                case 1:
                    printf("Green ");
                    break;
                case 2:
                    printf("Yellow ");
                    break;
                case 3:
                    printf("Red ");
                    break;
            }
        }
        printf("\n");

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return 0;
}