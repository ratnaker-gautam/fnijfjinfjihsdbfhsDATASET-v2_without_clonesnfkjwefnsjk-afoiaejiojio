//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of lights in the home
#define MAX_LIGHTS 10

// Define the data structure for a light
typedef struct {
    bool is_on;
    char *name;
} light;

// Create an array of lights
light lights[MAX_LIGHTS];

// Function to initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].is_on = false;
        lights[i].name = "Light";
    }
}

// Function to turn a light on
void turn_on_light(int light_index) {
    if (light_index < 0 || light_index >= MAX_LIGHTS) {
        printf("Invalid light index: %d\n", light_index);
        return;
    }

    lights[light_index].is_on = true;
    printf("Light %s turned on!\n", lights[light_index].name);
}

// Function to turn a light off
void turn_off_light(int light_index) {
    if (light_index < 0 || light_index >= MAX_LIGHTS) {
        printf("Invalid light index: %d\n", light_index);
        return;
    }

    lights[light_index].is_on = false;
    printf("Light %s turned off!\n", lights[light_index].name);
}

// Function to print the status of all lights
void print_lights() {
    printf("Lights:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("  %d: %s\n", i, lights[i].is_on ? "On" : "Off");
    }
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Turn on light 0
    turn_on_light(0);

    // Turn off light 2
    turn_off_light(2);

    // Print the status of all lights
    print_lights();

    return 0;
}