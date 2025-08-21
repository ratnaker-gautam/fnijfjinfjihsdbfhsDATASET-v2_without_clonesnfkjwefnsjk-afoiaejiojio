//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of lights in the smart home.
#define MAX_LIGHTS 10

// Define the states of a light.
typedef enum {
    LIGHT_STATE_OFF,
    LIGHT_STATE_ON,
    LIGHT_STATE_DIMMED
} light_state_t;

// Define a light structure.
typedef struct {
    char name[32];
    light_state_t state;
    int brightness;
} light_t;

// Create an array of lights.
light_t lights[MAX_LIGHTS];

// Initialize the smart home lights.
void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "");
        lights[i].state = LIGHT_STATE_OFF;
        lights[i].brightness = 0;
    }
}

// Turn on a light.
void turn_on_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_STATE_ON;
            printf("Light %s turned on.\n", name);
            return;
        }
    }

    printf("Light %s not found.\n", name);
}

// Turn off a light.
void turn_off_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_STATE_OFF;
            printf("Light %s turned off.\n", name);
            return;
        }
    }

    printf("Light %s not found.\n", name);
}

// Dim a light.
void dim_light(char *name, int brightness) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_STATE_DIMMED;
            lights[i].brightness = brightness;
            printf("Light %s dimmed to %d%%.\n", name, brightness);
            return;
        }
    }

    printf("Light %s not found.\n", name);
}

// Print the status of all lights.
void print_lights_status() {
    printf("Smart Home Lights Status:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("Light %s: ", lights[i].name);
        switch (lights[i].state) {
            case LIGHT_STATE_OFF:
                printf("Off\n");
                break;
            case LIGHT_STATE_ON:
                printf("On\n");
                break;
            case LIGHT_STATE_DIMMED:
                printf("Dimmed to %d%%\n", lights[i].brightness);
                break;
        }
    }
}

// Main function.
int main() {
    // Initialize the smart home lights.
    initialize_lights();

    // Turn on the living room light.
    turn_on_light("Living Room");

    // Dim the kitchen light to 50%.
    dim_light("Kitchen", 50);

    // Turn off the bedroom light.
    turn_off_light("Bedroom");

    // Print the status of all lights.
    print_lights_status();

    return 0;
}