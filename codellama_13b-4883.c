//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
/*
 * Traffic Light Controller
 * by [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>

// Define the traffic light states
typedef enum {
    RED,
    YELLOW,
    GREEN
} light_state_t;

// Define the traffic light controller struct
typedef struct {
    light_state_t state;
    int duration;
} traffic_light_t;

// Define the traffic light functions
void update_light_state(traffic_light_t *light) {
    switch (light->state) {
        case RED:
            printf("Red light on\n");
            light->duration = 10;
            break;
        case YELLOW:
            printf("Yellow light on\n");
            light->duration = 5;
            break;
        case GREEN:
            printf("Green light on\n");
            light->duration = 30;
            break;
    }
}

void advance_light_state(traffic_light_t *light) {
    switch (light->state) {
        case RED:
            light->state = YELLOW;
            break;
        case YELLOW:
            light->state = GREEN;
            break;
        case GREEN:
            light->state = RED;
            break;
    }
}

int main(void) {
    // Initialize the traffic light controller
    traffic_light_t light;
    light.state = RED;
    light.duration = 0;

    // Loop until the traffic light is turned off
    while (light.state != GREEN) {
        // Update the light state
        update_light_state(&light);

        // Advance the light state
        advance_light_state(&light);

        // Decrement the duration
        light.duration--;

        // Wait for the duration
        sleep(1);
    }

    return 0;
}