//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Constants
#define NUM_LIGHTS 3
#define CYCLE_TIME 10 // in seconds

// Enums
typedef enum { RED, YELLOW, GREEN } LightState;

// Structs
typedef struct {
    LightState state;
    int time_remaining;
} Light;

// Functions
void print_state(Light* lights);
bool check_cycle_complete(Light* lights);
void update_lights(Light* lights);
void set_light(Light* light, LightState state);

int main() {
    // Initialize the lights
    Light lights[NUM_LIGHTS];
    lights[0].state = RED;
    lights[0].time_remaining = CYCLE_TIME;
    lights[1].state = YELLOW;
    lights[1].time_remaining = 0;
    lights[2].state = GREEN;
    lights[2].time_remaining = CYCLE_TIME;

    // Main loop
    while (true) {
        // Print the current state of the lights
        print_state(lights);

        // Check if the cycle is complete
        if (check_cycle_complete(lights)) {
            update_lights(lights);
        }

        // Update the time remaining for each light
        for (int i = 0; i < NUM_LIGHTS; i++) {
            lights[i].time_remaining--;
        }

        // Delay for 1 second
        sleep(1);
    }

    return 0;
}

void print_state(Light* lights) {
    printf("Current state of the lights:\n");
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d: ", i + 1);
        switch (lights[i].state) {
            case RED:
                printf("RED");
                break;
            case YELLOW:
                printf("YELLOW");
                break;
            case GREEN:
                printf("GREEN");
                break;
        }
        printf("\n");
    }
}

bool check_cycle_complete(Light* lights) {
    // Check if all lights have 0 time remaining
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].time_remaining != 0) {
            return false;
        }
    }

    return true;
}

void update_lights(Light* lights) {
    // Set the next light to green
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].state == RED) {
            lights[i].state = GREEN;
            lights[i].time_remaining = CYCLE_TIME;
        } else if (lights[i].state == YELLOW) {
            lights[i].state = RED;
            lights[i].time_remaining = CYCLE_TIME;
        } else if (lights[i].state == GREEN) {
            lights[i].state = YELLOW;
            lights[i].time_remaining = 5; // Yellow light duration
        }
    }
}

void set_light(Light* light, LightState state) {
    light->state = state;
    light->time_remaining = (state == RED) ? CYCLE_TIME : 5;
}