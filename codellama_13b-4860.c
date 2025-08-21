//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
/*
 * Traffic Light Controller
 *
 * A unique C Traffic Light Controller example program in a shocked style
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Define the traffic light states
typedef enum { RED, YELLOW, GREEN } state_t;

// Define the traffic light structure
typedef struct {
    state_t state;
    int duration;
} traffic_light_t;

// Define the traffic light array
traffic_light_t traffic_lights[3];

// Define the function to print the traffic light state
void print_state(traffic_light_t *light) {
    switch (light->state) {
        case RED:
            printf("Red\n");
            break;
        case YELLOW:
            printf("Yellow\n");
            break;
        case GREEN:
            printf("Green\n");
            break;
    }
}

// Define the function to update the traffic light state
void update_state(traffic_light_t *light) {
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

// Define the function to update the traffic light duration
void update_duration(traffic_light_t *light) {
    light->duration = rand() % 5 + 1;
}

// Define the main function
int main() {
    // Initialize the traffic light array
    traffic_lights[0].state = RED;
    traffic_lights[1].state = YELLOW;
    traffic_lights[2].state = GREEN;

    // Initialize the traffic light durations
    update_duration(&traffic_lights[0]);
    update_duration(&traffic_lights[1]);
    update_duration(&traffic_lights[2]);

    // Loop until the program is terminated
    while (1) {
        // Print the current traffic light states
        print_state(&traffic_lights[0]);
        print_state(&traffic_lights[1]);
        print_state(&traffic_lights[2]);

        // Update the traffic light states and durations
        update_state(&traffic_lights[0]);
        update_state(&traffic_lights[1]);
        update_state(&traffic_lights[2]);
        update_duration(&traffic_lights[0]);
        update_duration(&traffic_lights[1]);
        update_duration(&traffic_lights[2]);

        // Wait for the traffic light duration
        sleep(traffic_lights[0].duration);
    }

    return 0;
}