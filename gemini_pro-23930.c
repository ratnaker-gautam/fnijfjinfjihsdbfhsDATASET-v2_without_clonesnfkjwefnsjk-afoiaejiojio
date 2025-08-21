//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: real-life
// Smart Home Light Control System

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the maximum number of lights in the system
#define MAX_LIGHTS 10

// Define the states of a light
typedef enum {
    LIGHT_OFF,
    LIGHT_ON,
    LIGHT_DIMMED
} light_state;

// Define the structure of a light
typedef struct {
    char name[20];
    light_state state;
    int brightness;
    bool motion_detected;
} light;

// Create an array of lights
light lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "Light ");
        lights[i].state = LIGHT_OFF;
        lights[i].brightness = 0;
        lights[i].motion_detected = false;
    }
}

// Turn on a light
void turn_on(char *light_name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, light_name) == 0) {
            lights[i].state = LIGHT_ON;
            printf("Turned on %s\n", lights[i].name);
            return;
        }
    }

    printf("Could not find light with name %s\n", light_name);
}

// Turn off a light
void turn_off(char *light_name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, light_name) == 0) {
            lights[i].state = LIGHT_OFF;
            printf("Turned off %s\n", lights[i].name);
            return;
        }
    }

    printf("Could not find light with name %s\n", light_name);
}

// Dim a light
void dim(char *light_name, int brightness) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, light_name) == 0) {
            lights[i].state = LIGHT_DIMMED;
            lights[i].brightness = brightness;
            printf("Dimmed %s to %d%%\n", lights[i].name, brightness);
            return;
        }
    }

    printf("Could not find light with name %s\n", light_name);
}

// Detect motion near a light
void detect_motion(char *light_name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, light_name) == 0) {
            lights[i].motion_detected = true;
            printf("Motion detected near %s\n", lights[i].name);
            return;
        }
    }

    printf("Could not find light with name %s\n", light_name);
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Turn on the kitchen light
    turn_on("Kitchen Light");

    // Dim the living room light to 50%
    dim("Living Room Light", 50);

    // Detect motion near the bedroom light
    detect_motion("Bedroom Light");

    // Turn off all lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        turn_off(lights[i].name);
    }

    return 0;
}