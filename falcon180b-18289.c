//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_LIGHTS 4
#define LIGHT_DURATION 5 // seconds

// Struct for storing the state of each light
typedef struct {
    int current_state;
    int countdown_timer;
} light_t;

// Struct for storing the state of the traffic light controller
typedef struct {
    light_t lights[NUM_LIGHTS];
    int current_light;
} traffic_light_controller_t;

// Function for initializing the traffic light controller
void init_traffic_light_controller(traffic_light_controller_t *controller) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        controller->lights[i].current_state = RED_LIGHT;
        controller->lights[i].countdown_timer = LIGHT_DURATION;
    }
    controller->current_light = 0;
}

// Function for updating the state of the traffic light controller
void update_traffic_light_controller(traffic_light_controller_t *controller) {
    // Decrement the countdown timer for the current light
    controller->lights[controller->current_light].countdown_timer--;
    
    // If the countdown timer has reached 0, switch to the next light
    if (controller->lights[controller->current_light].countdown_timer == 0) {
        switch_to_next_light(controller);
    }
}

// Function for switching to the next light in the sequence
void switch_to_next_light(traffic_light_controller_t *controller) {
    // Reset the countdown timer for the current light
    controller->lights[controller->current_light].countdown_timer = LIGHT_DURATION;
    
    // Increment the current light index and wrap around if necessary
    controller->current_light++;
    if (controller->current_light >= NUM_LIGHTS) {
        controller->current_light = 0;
    }
}

// Function for printing the current state of the traffic light controller
void print_traffic_light_controller(traffic_light_controller_t *controller) {
    printf("Current light: ");
    switch (controller->lights[controller->current_light].current_state) {
        case RED_LIGHT:
            printf("red\n");
            break;
        case YELLOW_LIGHT:
            printf("yellow\n");
            break;
        case GREEN_LIGHT:
            printf("green\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("pedestrian\n");
            break;
        default:
            printf("unknown\n");
            break;
    }
}

// Main function for running the traffic light controller simulation
int main() {
    // Initialize the traffic light controller
    traffic_light_controller_t controller;
    init_traffic_light_controller(&controller);

    // Loop indefinitely, updating the traffic light controller state and printing the current state
    while (TRUE) {
        update_traffic_light_controller(&controller);
        print_traffic_light_controller(&controller);
        usleep(1000000); // Sleep for 1 second between updates
    }

    return 0;
}