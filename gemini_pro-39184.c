//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

// Define the maximum number of lights in the house
#define MAX_LIGHTS 100

// Define the states of a light
typedef enum {
    LIGHT_OFF,
    LIGHT_ON
} light_state;

// Define the structure of a light
typedef struct {
    uint8_t id;
    char *name;
    light_state state;
} light;

// Create an array of lights
light lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].name = NULL;
        lights[i].state = LIGHT_OFF;
    }
}

// Turn on a light
void turn_on_light(uint8_t id) {
    if (id < 0 || id >= MAX_LIGHTS) {
        return;
    }

    lights[id].state = LIGHT_ON;
}

// Turn off a light
void turn_off_light(uint8_t id) {
    if (id < 0 || id >= MAX_LIGHTS) {
        return;
    }

    lights[id].state = LIGHT_OFF;
}

// Get the state of a light
light_state get_light_state(uint8_t id) {
    if (id < 0 || id >= MAX_LIGHTS) {
        return LIGHT_OFF;
    }

    return lights[id].state;
}

// Print the state of all lights
void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("Light %d: %s\n", lights[i].id, lights[i].state == LIGHT_ON ? "ON" : "OFF");
    }
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Turn on some lights
    turn_on_light(0);
    turn_on_light(2);
    turn_on_light(4);

    // Print the state of all lights
    print_lights();

    return 0;
}