//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_LIGHT_DURATION 10 // in seconds
#define GREEN_LIGHT_DURATION 30 // in seconds
#define YELLOW_LIGHT_DURATION 5 // in seconds
#define NUM_LANES 4

void print_traffic_lights(int lights[NUM_LANES]) {
    for (int i = 0; i < NUM_LANES; i++) {
        switch(lights[i]) {
            case 1:
                printf("Lane %d: Red light\n", i + 1);
                break;
            case 2:
                printf("Lane %d: Green light\n", i + 1);
                break;
            case 3:
                printf("Lane %d: Yellow light\n", i + 1);
                break;
            default:
                printf("Lane %d: Unknown light\n", i + 1);
                break;
        }
    }
}

int main() {
    int lights[NUM_LANES] = {1, 1, 1, 1}; // Initialize all lights to red
    int current_lane = 0;
    int current_light = 1; // Red light
    int light_duration = RED_LIGHT_DURATION;

    srand(time(NULL)); // Seed the random number generator

    while (1) {
        print_traffic_lights(lights); // Print the current state of the lights

        if (light_duration == 0) { // Time to change the light
            current_light = rand() % 4; // Choose a random light
            light_duration = rand() % (RED_LIGHT_DURATION + GREEN_LIGHT_DURATION + YELLOW_LIGHT_DURATION) + 1; // Choose a random duration
        }

        switch(current_light) {
            case 1:
                lights[current_lane] = 1; // Red light
                break;
            case 2:
                lights[current_lane] = 2; // Green light
                break;
            case 3:
                lights[current_lane] = 3; // Yellow light
                break;
            default:
                printf("Error: Invalid light\n");
                exit(1);
        }

        current_lane = (current_lane + 1) % NUM_LANES; // Move to the next lane

        usleep(1000000); // Sleep for 1 second
        light_duration--; // Decrement the duration
    }

    return 0;
}