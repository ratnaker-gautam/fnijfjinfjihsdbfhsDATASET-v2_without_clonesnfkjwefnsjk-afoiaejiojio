//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LIGHTS 4
#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int main() {
    int lights[MAX_LIGHTS];
    int current_time = 0;
    int time_interval = 5; // in seconds

    srand(time(NULL));

    // Initialize the lights randomly
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i] = rand() % 3;
    }

    while (1) {
        current_time++;

        // Update the lights every 5 seconds
        if (current_time % time_interval == 0) {
            for (int i = 0; i < MAX_LIGHTS; i++) {
                if (lights[i] == RED_LIGHT) {
                    lights[i] = GREEN_LIGHT;
                } else if (lights[i] == YELLOW_LIGHT) {
                    lights[i] = RED_LIGHT;
                } else if (lights[i] == GREEN_LIGHT) {
                    lights[i] = YELLOW_LIGHT;
                } else if (lights[i] == PEDESTRIAN_LIGHT) {
                    lights[i] = RED_LIGHT;
                }
            }
        }

        // Print the current state of the lights
        printf("Current state of the lights:\n");
        for (int i = 0; i < MAX_LIGHTS; i++) {
            if (lights[i] == RED_LIGHT) {
                printf("Light %d is red.\n", i + 1);
            } else if (lights[i] == YELLOW_LIGHT) {
                printf("Light %d is yellow.\n", i + 1);
            } else if (lights[i] == GREEN_LIGHT) {
                printf("Light %d is green.\n", i + 1);
            } else if (lights[i] == PEDESTRIAN_LIGHT) {
                printf("Light %d is pedestrian.\n", i + 1);
            }
        }

        // Wait for 1 second before updating again
        sleep(1);
    }

    return 0;
}