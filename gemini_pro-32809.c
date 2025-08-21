//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of lights in the home
#define MAX_LIGHTS 10

// Define the different states a light can be in
typedef enum {
    OFF,
    ON,
    DIM
} light_state_t;

// Define a structure to represent a light
typedef struct {
    char *name;
    light_state_t state;
    int brightness;
} light_t;

// Create an array of lights
light_t lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].name = NULL;
        lights[i].state = OFF;
        lights[i].brightness = 0;
    }
}

// Add a light to the array
bool add_light(char *name) {
    // Check if the array is full
    if (lights[MAX_LIGHTS - 1].name != NULL) {
        return false;
    }

    // Find an empty spot in the array
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name == NULL) {
            break;
        }
    }

    // Add the light to the array
    lights[i].name = name;
    lights[i].state = OFF;
    lights[i].brightness = 0;

    return true;
}

// Turn on a light
bool turn_on_light(char *name) {
    // Find the light by name
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            break;
        }
    }

    // Check if the light was found
    if (i == MAX_LIGHTS) {
        return false;
    }

    // Turn on the light
    lights[i].state = ON;

    return true;
}

// Turn off a light
bool turn_off_light(char *name) {
    // Find the light by name
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            break;
        }
    }

    // Check if the light was found
    if (i == MAX_LIGHTS) {
        return false;
    }

    // Turn off the light
    lights[i].state = OFF;

    return true;
}

// Dim a light
bool dim_light(char *name, int brightness) {
    // Find the light by name
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            break;
        }
    }

    // Check if the light was found
    if (i == MAX_LIGHTS) {
        return false;
    }

    // Dim the light
    lights[i].state = DIM;
    lights[i].brightness = brightness;

    return true;
}

// Print the status of all lights
void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name != NULL) {
            printf("%s: ", lights[i].name);

            switch (lights[i].state) {
                case OFF:
                    printf("Off\n");
                    break;
                case ON:
                    printf("On\n");
                    break;
                case DIM:
                    printf("Dimmed to %d%%\n", lights[i].brightness);
                    break;
            }
        }
    }
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Add some lights to the array
    add_light("Kitchen Light");
    add_light("Living Room Light");
    add_light("Bedroom Light");

    // Turn on the kitchen light
    turn_on_light("Kitchen Light");

    // Dim the living room light
    dim_light("Living Room Light", 50);

    // Turn off the bedroom light
    turn_off_light("Bedroom Light");

    // Print the status of all lights
    print_lights();

    return 0;
}