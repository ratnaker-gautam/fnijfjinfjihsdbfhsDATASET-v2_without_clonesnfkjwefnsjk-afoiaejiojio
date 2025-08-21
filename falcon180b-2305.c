//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3
#define NUM_LIGHTS 4

int main() {
    // Initialize all lights to red
    int lights[NUM_LIGHTS] = {RED, RED, RED, PEDESTRIAN};
    int current_light = 0;

    // Set up the timing for each light
    int red_time = 10;
    int yellow_time = 3;
    int green_time = 15;
    int ped_time = 7;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Main loop for the traffic light controller
    while (1) {
        // Check if it's time to change the light
        if (--lights[current_light] == 0) {
            // Randomly choose the next light
            int next_light = rand() % NUM_LIGHTS;

            // Make sure we don't go from green to red directly
            while (next_light == GREEN && current_light!= YELLOW) {
                next_light = rand() % NUM_LIGHTS;
            }

            // Update the current light and timing
            current_light = next_light;
            switch (current_light) {
                case RED:
                    lights[current_light] = red_time;
                    break;
                case YELLOW:
                    lights[current_light] = yellow_time;
                    break;
                case GREEN:
                    lights[current_light] = green_time;
                    break;
                case PEDESTRIAN:
                    lights[current_light] = ped_time;
                    break;
            }
        }

        // Print the current light
        printf("Current light: ");
        switch (current_light) {
            case RED:
                printf("red\n");
                break;
            case YELLOW:
                printf("yellow\n");
                break;
            case GREEN:
                printf("green\n");
                break;
            case PEDESTRIAN:
                printf("pedestrian\n");
                break;
        }

        // Wait for the appropriate amount of time
        sleep(lights[current_light]);
    }

    return 0;
}