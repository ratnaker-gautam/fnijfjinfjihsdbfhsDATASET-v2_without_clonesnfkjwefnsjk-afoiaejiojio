//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 5
#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define LIGHT_DELAY 3

int main() {
    int lights[NUM_LIGHTS];
    srand(time(NULL));

    // Initialize lights
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i] = rand() % 3;
    }

    while (1) {
        // Print current light configuration
        for (int i = 0; i < NUM_LIGHTS; i++) {
            switch (lights[i]) {
                case RED_LIGHT:
                    printf("Light %d is red\n", i + 1);
                    break;
                case YELLOW_LIGHT:
                    printf("Light %d is yellow\n", i + 1);
                    break;
                case GREEN_LIGHT:
                    printf("Light %d is green\n", i + 1);
                    break;
            }
        }

        // Update lights
        for (int i = 0; i < NUM_LIGHTS; i++) {
            if (lights[i] == RED_LIGHT) {
                lights[i] = YELLOW_LIGHT;
            } else if (lights[i] == YELLOW_LIGHT) {
                lights[i] = GREEN_LIGHT;
            } else if (lights[i] == GREEN_LIGHT) {
                lights[i] = RED_LIGHT;
            }
        }

        // Wait before updating again
        for (int i = 0; i < NUM_LIGHTS; i++) {
            int delay = rand() % LIGHT_DELAY + 1;
            printf("Light %d will change in %d seconds\n", i + 1, delay);
            sleep(delay);
        }
    }

    return 0;
}