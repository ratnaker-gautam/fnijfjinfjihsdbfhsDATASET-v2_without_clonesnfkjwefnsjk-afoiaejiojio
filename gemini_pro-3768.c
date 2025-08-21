//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the light states
typedef enum {
    LIGHT_OFF,
    LIGHT_ON
} light_state_t;

// Define the light control structure
typedef struct {
    uint8_t id;
    char *name;
    light_state_t state;
} light_control_t;

// Create an array of lights
light_control_t lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].name = NULL;
        lights[i].state = LIGHT_OFF;
    }
}

// Set the name of a light
void set_light_name(uint8_t id, char *name) {
    if (id < MAX_LIGHTS) {
        lights[id].name = name;
    }
}

// Turn a light on
void turn_light_on(uint8_t id) {
    if (id < MAX_LIGHTS) {
        lights[id].state = LIGHT_ON;
    }
}

// Turn a light off
void turn_light_off(uint8_t id) {
    if (id < MAX_LIGHTS) {
        lights[id].state = LIGHT_OFF;
    }
}

// Toggle the state of a light
void toggle_light(uint8_t id) {
    if (id < MAX_LIGHTS) {
        if (lights[id].state == LIGHT_ON) {
            lights[id].state = LIGHT_OFF;
        } else {
            lights[id].state = LIGHT_ON;
        }
    }
}

// Get the state of a light
light_state_t get_light_state(uint8_t id) {
    if (id < MAX_LIGHTS) {
        return lights[id].state;
    }

    return LIGHT_OFF;
}

// Print the status of all lights
void print_lights() {
    printf("Lights:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("  - %s (ID: %d, State: %s)\n", lights[i].name, lights[i].id, lights[i].state == LIGHT_ON ? "ON" : "OFF");
    }
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Set the names of the lights
    set_light_name(0, "Kitchen");
    set_light_name(1, "Living Room");
    set_light_name(2, "Bedroom");

    // Turn on the kitchen light
    turn_light_on(0);

    // Toggle the living room light
    toggle_light(1);

    // Print the status of all lights
    print_lights();

    return 0;
}