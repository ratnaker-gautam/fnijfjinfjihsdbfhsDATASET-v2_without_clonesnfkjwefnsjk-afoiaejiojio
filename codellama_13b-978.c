//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
/*
 * Traffic Light Controller
 *
 * Author: [Your Name]
 * Date:   [Date]
 */

#include <stdio.h>
#include <stdlib.h>

#define TOTAL_LIGHTS 4  // Total number of lights

// Define the light states
typedef enum {
    RED,
    GREEN,
    YELLOW,
    STOP
} light_state_t;

// Define the light control structure
typedef struct {
    light_state_t state;
    int duration;
    int counter;
} light_control_t;

// Define the lights
light_control_t lights[TOTAL_LIGHTS] = {
    { RED, 5, 0 },    // Light 1: RED, duration 5 seconds
    { GREEN, 20, 0 }, // Light 2: GREEN, duration 20 seconds
    { YELLOW, 5, 0 }, // Light 3: YELLOW, duration 5 seconds
    { STOP, 5, 0 }    // Light 4: STOP, duration 5 seconds
};

// Define the main function
int main(void) {
    // Initialize the lights
    for (int i = 0; i < TOTAL_LIGHTS; i++) {
        lights[i].state = RED;
        lights[i].duration = 5;
        lights[i].counter = 0;
    }

    // Main loop
    while (1) {
        // Check if any lights need to change state
        for (int i = 0; i < TOTAL_LIGHTS; i++) {
            if (lights[i].counter == lights[i].duration) {
                lights[i].counter = 0;
                switch (lights[i].state) {
                    case RED:
                        lights[i].state = GREEN;
                        break;
                    case GREEN:
                        lights[i].state = YELLOW;
                        break;
                    case YELLOW:
                        lights[i].state = RED;
                        break;
                    case STOP:
                        lights[i].state = RED;
                        break;
                }
            }
        }

        // Update the lights
        for (int i = 0; i < TOTAL_LIGHTS; i++) {
            if (lights[i].state == RED) {
                printf("Light %d: RED\n", i + 1);
            } else if (lights[i].state == GREEN) {
                printf("Light %d: GREEN\n", i + 1);
            } else if (lights[i].state == YELLOW) {
                printf("Light %d: YELLOW\n", i + 1);
            } else if (lights[i].state == STOP) {
                printf("Light %d: STOP\n", i + 1);
            }
        }

        // Wait for a second
        sleep(1);

        // Increment the counters
        for (int i = 0; i < TOTAL_LIGHTS; i++) {
            lights[i].counter++;
        }
    }

    return 0;
}