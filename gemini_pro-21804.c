//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>

// States of a traffic light
enum light_state {
    GREEN,
    YELLOW,
    RED
};

// State of the traffic light controller
struct controller {
    enum light_state green_light;
    enum light_state yellow_light;
    enum light_state red_light;
};

// Initialize the traffic light controller
struct controller init_controller(void) {
    struct controller c;
    c.green_light = GREEN;
    c.yellow_light = YELLOW;
    c.red_light = RED;
    return c;
}

// Run the traffic light controller
void run_controller(struct controller *c) {
    while (true) {
        // Display the state of the traffic light
        printf("Green: %s, Yellow: %s, Red: %s\n",
               c->green_light == GREEN ? "ON" : "OFF",
               c->yellow_light == YELLOW ? "ON" : "OFF",
               c->red_light == RED ? "ON" : "OFF");

        // Wait for the green light to turn off
        while (c->green_light == GREEN) {
            // Simulate the passing of time
            sleep(1);
        }

        // Turn on the yellow light
        c->yellow_light = YELLOW;

        // Wait for the yellow light to turn off
        while (c->yellow_light == YELLOW) {
            // Simulate the passing of time
            sleep(1);
        }

        // Turn on the red light
        c->red_light = RED;

        // Wait for the red light to turn off
        while (c->red_light == RED) {
            // Simulate the passing of time
            sleep(1);
        }

        // Turn on the green light
        c->green_light = GREEN;
    }
}

// Main function
int main(void) {
    // Initialize the traffic light controller
    struct controller c = init_controller();

    // Run the traffic light controller
    run_controller(&c);

    return 0;
}