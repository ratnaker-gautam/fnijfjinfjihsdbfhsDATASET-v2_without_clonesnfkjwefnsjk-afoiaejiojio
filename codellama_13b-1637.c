//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
// Traffic Light Controller Example Program

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Define the states of the traffic light
enum traffic_light_state {
    RED,
    YELLOW,
    GREEN
};

// Define the traffic light structure
struct traffic_light {
    enum traffic_light_state state;
    int duration;
};

// Define the traffic light controller structure
struct traffic_light_controller {
    struct traffic_light lights[4];
    int current_light;
};

// Function to initialize the traffic light controller
void init_traffic_light_controller(struct traffic_light_controller *ctl) {
    // Set the current light to 0
    ctl->current_light = 0;

    // Initialize the traffic lights
    for (int i = 0; i < 4; i++) {
        ctl->lights[i].state = RED;
        ctl->lights[i].duration = 5;
    }
}

// Function to update the traffic light state
void update_traffic_light_state(struct traffic_light_controller *ctl) {
    // Get the current light
    struct traffic_light *light = &ctl->lights[ctl->current_light];

    // Check the current state
    switch (light->state) {
        case RED:
            // Change the state to yellow
            light->state = YELLOW;
            break;
        case YELLOW:
            // Change the state to green
            light->state = GREEN;
            break;
        case GREEN:
            // Change the state to red
            light->state = RED;
            break;
    }

    // Increment the current light
    ctl->current_light = (ctl->current_light + 1) % 4;
}

// Function to update the traffic light duration
void update_traffic_light_duration(struct traffic_light_controller *ctl) {
    // Get the current light
    struct traffic_light *light = &ctl->lights[ctl->current_light];

    // Decrement the duration
    light->duration--;

    // Check if the duration is 0
    if (light->duration == 0) {
        // Update the state
        update_traffic_light_state(ctl);

        // Reset the duration
        light->duration = 5;
    }
}

// Function to print the traffic light state
void print_traffic_light_state(struct traffic_light_controller *ctl) {
    // Get the current light
    struct traffic_light *light = &ctl->lights[ctl->current_light];

    // Print the current state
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

int main() {
    // Initialize the traffic light controller
    struct traffic_light_controller ctl;
    init_traffic_light_controller(&ctl);

    // Loop forever
    while (1) {
        // Update the traffic light duration
        update_traffic_light_duration(&ctl);

        // Print the traffic light state
        print_traffic_light_state(&ctl);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}