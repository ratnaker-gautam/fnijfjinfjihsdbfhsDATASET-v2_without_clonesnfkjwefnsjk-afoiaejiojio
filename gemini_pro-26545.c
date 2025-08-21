//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights that can be controlled
#define MAX_LIGHTS 10

// Define the states of a light
typedef enum {
    OFF,
    ON,
    BLINKING
} light_state;

// Define the structure of a light
typedef struct {
    char *name;
    light_state state;
} light;

// Create an array of lights
light lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].name = NULL;
        lights[i].state = OFF;
    }
}

// Add a light to the array
int add_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name == NULL) {
            lights[i].name = strdup(name);
            return i;
        }
    }

    return -1;
}

// Remove a light from the array
int remove_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            free(lights[i].name);
            lights[i].name = NULL;
            lights[i].state = OFF;
            return i;
        }
    }

    return -1;
}

// Turn a light on
int turn_on(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = ON;
            return i;
        }
    }

    return -1;
}

// Turn a light off
int turn_off(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = OFF;
            return i;
        }
    }

    return -1;
}

// Make a light blink
int blink(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = BLINKING;
            return i;
        }
    }

    return -1;
}

// Get the state of a light
light_state get_state(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return lights[i].state;
        }
    }

    return -1;
}

// Print the state of all lights
void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name != NULL) {
            printf("%s: ", lights[i].name);
            switch (lights[i].state) {
                case OFF:
                    printf("OFF\n");
                    break;
                case ON:
                    printf("ON\n");
                    break;
                case BLINKING:
                    printf("BLINKING\n");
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
    add_light("Living Room Light");
    add_light("Kitchen Light");
    add_light("Bedroom Light");

    // Turn on the living room light
    turn_on("Living Room Light");

    // Turn off the kitchen light
    turn_off("Kitchen Light");

    // Make the bedroom light blink
    blink("Bedroom Light");

    // Print the state of all lights
    print_lights();

    return 0;
}