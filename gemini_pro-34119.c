//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

// Define the maximum number of lights in the smart home
#define MAX_LIGHTS 10

// Define the states of a light
typedef enum {
    LIGHT_OFF,
    LIGHT_ON,
    LIGHT_DIM
} light_state_t;

// Define the structure of a light
typedef struct {
    char *name;
    light_state_t state;
    uint8_t brightness;
} light_t;

// Create an array of lights
light_t lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].name = NULL;
        lights[i].state = LIGHT_OFF;
        lights[i].brightness = 0;
    }
}

// Add a light to the smart home
void add_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name == NULL) {
            lights[i].name = name;
            lights[i].state = LIGHT_OFF;
            lights[i].brightness = 0;
            break;
        }
    }
}

// Turn on a light
void turn_on_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_ON;
            break;
        }
    }
}

// Turn off a light
void turn_off_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_OFF;
            break;
        }
    }
}

// Dim a light
void dim_light(char *name, uint8_t brightness) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_DIM;
            lights[i].brightness = brightness;
            break;
        }
    }
}

// Get the state of a light
light_state_t get_light_state(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return lights[i].state;
        }
    }
    return LIGHT_OFF;
}

// Get the brightness of a light
uint8_t get_light_brightness(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return lights[i].brightness;
        }
    }
    return 0;
}

// Print the status of all lights
void print_lights_status() {
    printf("Lights status:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name != NULL) {
            printf("  %s: ", lights[i].name);
            switch (lights[i].state) {
                case LIGHT_OFF:
                    printf("off\n");
                    break;
                case LIGHT_ON:
                    printf("on\n");
                    break;
                case LIGHT_DIM:
                    printf("dimmed to %d%%\n", lights[i].brightness);
                    break;
            }
        }
    }
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Add some lights to the smart home
    add_light("Living Room Light");
    add_light("Bedroom Light");
    add_light("Kitchen Light");

    // Turn on the living room light
    turn_on_light("Living Room Light");

    // Dim the bedroom light to 50%
    dim_light("Bedroom Light", 50);

    // Turn off the kitchen light
    turn_off_light("Kitchen Light");

    // Print the status of all lights
    print_lights_status();

    return 0;
}