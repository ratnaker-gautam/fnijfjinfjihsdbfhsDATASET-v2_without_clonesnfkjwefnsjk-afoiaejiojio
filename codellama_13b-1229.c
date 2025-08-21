//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
// Traffic Light Controller Example Program
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define NUM_LIGHTS 4
#define SLEEP_TIME 5 // seconds

// Define the states of the traffic lights
enum traffic_light_states {
    RED,
    YELLOW,
    GREEN
};

// Define the traffic light structure
struct traffic_light {
    enum traffic_light_states state;
    int id;
};

// Define the traffic lights
struct traffic_light lights[NUM_LIGHTS] = {
    {RED, 1},
    {YELLOW, 2},
    {GREEN, 3},
    {GREEN, 4}
};

// Define the signal handler
void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("Exiting program...\n");
        exit(0);
    }
}

int main() {
    // Set up signal handler
    signal(SIGINT, signal_handler);

    // Loop forever
    while (1) {
        // Iterate through each light and change its state
        for (int i = 0; i < NUM_LIGHTS; i++) {
            // Get the current light
            struct traffic_light *light = &lights[i];

            // Print the current state
            printf("Light %d is %s\n", light->id, (light->state == RED ? "RED" : (light->state == YELLOW ? "YELLOW" : "GREEN")));

            // Change the state
            light->state = (light->state == RED ? YELLOW : (light->state == YELLOW ? GREEN : RED));
        }

        // Sleep for a while
        sleep(SLEEP_TIME);
    }

    return 0;
}