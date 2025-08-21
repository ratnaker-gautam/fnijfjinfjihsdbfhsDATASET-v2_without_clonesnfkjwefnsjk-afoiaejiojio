//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights that can be controlled
#define MAX_LIGHTS 10

// Define the states of a light
typedef enum {
    OFF,
    ON
} light_state;

// Define the structure of a light
typedef struct {
    char name[20];
    light_state state;
} light;

// Create an array of lights
light lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "");
        lights[i].state = OFF;
    }
}

// Print the status of the lights
void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
    }
}

// Turn a light on
void turn_on(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = ON;
            printf("%s turned on.\n", name);
            return;
        }
    }

    printf("Light %s not found.\n", name);
}

// Turn a light off
void turn_off(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = OFF;
            printf("%s turned off.\n", name);
            return;
        }
    }

    printf("Light %s not found.\n", name);
}

// Toggle the state of a light
void toggle(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = lights[i].state == ON ? OFF : ON;
            printf("%s toggled.\n", name);
            return;
        }
    }

    printf("Light %s not found.\n", name);
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Add a few lights
    strcpy(lights[0].name, "Living Room");
    strcpy(lights[1].name, "Kitchen");
    strcpy(lights[2].name, "Bedroom");

    // Print the status of the lights
    print_lights();

    // Turn on the living room light
    turn_on("Living Room");

    // Turn off the kitchen light
    turn_off("Kitchen");

    // Toggle the bedroom light
    toggle("Bedroom");

    // Print the status of the lights again
    print_lights();

    return 0;
}