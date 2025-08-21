//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the light states
#define LIGHT_OFF 0
#define LIGHT_ON 1

// Define the number of lights
#define NUM_LIGHTS 4

// Define the light names
char *light_names[] = {
    "Kitchen Light",
    "Living Room Light",
    "Bedroom Light",
    "Bathroom Light"
};

// Define the light states
int light_states[NUM_LIGHTS];

// Function to turn on a light
void turn_on_light(int light_index) {
    if (light_index < 0 || light_index >= NUM_LIGHTS) {
        printf("Invalid light index: %d\n", light_index);
        return;
    }

    if (light_states[light_index] == LIGHT_ON) {
        printf("Light %s is already on.\n", light_names[light_index]);
        return;
    }

    printf("Turning on light %s.\n", light_names[light_index]);
    light_states[light_index] = LIGHT_ON;
}

// Function to turn off a light
void turn_off_light(int light_index) {
    if (light_index < 0 || light_index >= NUM_LIGHTS) {
        printf("Invalid light index: %d\n", light_index);
        return;
    }

    if (light_states[light_index] == LIGHT_OFF) {
        printf("Light %s is already off.\n", light_names[light_index]);
        return;
    }

    printf("Turning off light %s.\n", light_names[light_index]);
    light_states[light_index] = LIGHT_OFF;
}

// Function to get the state of a light
int get_light_state(int light_index) {
    if (light_index < 0 || light_index >= NUM_LIGHTS) {
        printf("Invalid light index: %d\n", light_index);
        return -1;
    }

    return light_states[light_index];
}

// Function to print the state of all lights
void print_light_states() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("%s: %s\n", light_names[i], light_states[i] == LIGHT_ON ? "On" : "Off");
    }
}

// Main function
int main() {
    // Initialize the light states
    for (int i = 0; i < NUM_LIGHTS; i++) {
        light_states[i] = LIGHT_OFF;
    }

    // Print the initial light states
    printf("Initial light states:\n");
    print_light_states();

    // Turn on the kitchen light
    turn_on_light(0);

    // Turn off the living room light
    turn_off_light(1);

    // Print the updated light states
    printf("Updated light states:\n");
    print_light_states();

    // Get the state of the bedroom light
    int bedroom_light_state = get_light_state(2);
    printf("State of the bedroom light: %s\n", bedroom_light_state == LIGHT_ON ? "On" : "Off");

    return 0;
}