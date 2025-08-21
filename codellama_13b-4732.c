//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
// Traffic Light Controller
// Innovative Style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the states of the traffic light
enum light_states {
    RED,
    YELLOW,
    GREEN
};

// Define the traffic light controller
struct light_controller {
    enum light_states state;
    int timer;
};

// Initialize the traffic light controller
struct light_controller controller = {
    .state = RED,
    .timer = 0
};

// Set the initial state of the traffic light
void set_initial_state(struct light_controller* controller) {
    controller->state = RED;
    controller->timer = 0;
}

// Update the traffic light state
void update_state(struct light_controller* controller) {
    switch (controller->state) {
        case RED:
            controller->state = YELLOW;
            controller->timer = 3;
            break;
        case YELLOW:
            controller->state = GREEN;
            controller->timer = 5;
            break;
        case GREEN:
            controller->state = RED;
            controller->timer = 3;
            break;
    }
}

// Display the traffic light state
void display_state(struct light_controller* controller) {
    switch (controller->state) {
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

// The main function
int main() {
    set_initial_state(&controller);
    while (1) {
        update_state(&controller);
        display_state(&controller);
        sleep(1);
    }
    return 0;
}