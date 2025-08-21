//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of traffic lights and their duration in seconds
#define NUM_LIGHTS 4
#define GREEN_DURATION 10
#define YELLOW_DURATION 3
#define RED_DURATION 15

enum light_state {
    GREEN,
    YELLOW,
    RED
};

void light_change(enum light_state state) {
    switch (state) {
        case GREEN:
            printf("Green light\n");
            break;
        case YELLOW:
            printf("Yellow light\n");
            break;
        case RED:
            printf("Red light\n");
            break;
    }
}

int main() {
    enum light_state current_state[NUM_LIGHTS];
    enum light_state next_state[NUM_LIGHTS];
    int i;

    // Initialize all lights to red
    for (i = 0; i < NUM_LIGHTS; i++) {
        current_state[i] = RED;
        next_state[i] = RED;
    }

    // Start the traffic light cycle
    while (1) {
        // Change the light states
        for (i = 0; i < NUM_LIGHTS; i++) {
            current_state[i] = next_state[i];
        }

        // Wait for the appropriate duration for each light
        for (i = 0; i < NUM_LIGHTS; i++) {
            switch (current_state[i]) {
                case GREEN:
                    printf("Light %d is green for %d seconds\n", i + 1, GREEN_DURATION);
                    fflush(stdout);
                    break;
                case YELLOW:
                    printf("Light %d is yellow for %d seconds\n", i + 1, YELLOW_DURATION);
                    fflush(stdout);
                    break;
                case RED:
                    printf("Light %d is red for %d seconds\n", i + 1, RED_DURATION);
                    fflush(stdout);
                    break;
            }
            sleep(current_state[i]);
        }

        // Update the next state of each light
        for (i = 0; i < NUM_LIGHTS; i++) {
            if (current_state[i] == RED) {
                next_state[i] = GREEN;
            } else if (current_state[i] == YELLOW) {
                next_state[i] = RED;
            } else {
                next_state[i] = YELLOW;
            }
        }
    }

    return 0;
}