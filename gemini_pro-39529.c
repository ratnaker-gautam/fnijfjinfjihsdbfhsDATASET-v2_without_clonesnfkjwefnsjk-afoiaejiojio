//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_LIGHTS 10

// Structure to represent a light
typedef struct {
    bool is_on;
    char *name;
} light_t;

// Array of lights
light_t lights[MAX_LIGHTS];

// Function to turn on a light
void turn_on(light_t *light) {
    light->is_on = true;
    printf("Turning on %s\n", light->name);
}

// Function to turn off a light
void turn_off(light_t *light) {
    light->is_on = false;
    printf("Turning off %s\n", light->name);
}

// Function to toggle a light
void toggle(light_t *light) {
    light->is_on = !light->is_on;
    printf("Toggling %s\n", light->name);
}

// Function to print the status of all lights
void print_status() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s is %s\n", lights[i].name, lights[i].is_on ? "on" : "off");
    }
}

// Main function
int main() {
    // Initialize the lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].is_on = false;
        lights[i].name = malloc(10);
        sprintf(lights[i].name, "Light %d", i + 1);
    }

    // Print the initial status of the lights
    printf("Initial status:\n");
    print_status();

    // Turn on the first light
    turn_on(&lights[0]);

    // Toggle the second light
    toggle(&lights[1]);

    // Turn off the third light
    turn_off(&lights[2]);

    // Print the new status of the lights
    printf("\nNew status:\n");
    print_status();

    // Free the memory allocated for the light names
    for (int i = 0; i < MAX_LIGHTS; i++) {
        free(lights[i].name);
    }

    return 0;
}