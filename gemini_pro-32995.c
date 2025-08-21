//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 10

// Structure to represent a light
typedef struct {
    int id;
    int state; // 0 for off, 1 for on
    int brightness; // 0-100
} light;

// Array of lights
light lights[NUM_LIGHTS];

// Function to initialize the lights
void init_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].state = 0;
        lights[i].brightness = 0;
    }
}

// Function to turn a light on
void turn_on(int light_id) {
    lights[light_id].state = 1;
}

// Function to turn a light off
void turn_off(int light_id) {
    lights[light_id].state = 0;
}

// Function to set the brightness of a light
void set_brightness(int light_id, int brightness) {
    lights[light_id].brightness = brightness;
}

// Function to print the status of all lights
void print_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d: state %d, brightness %d\n", lights[i].id, lights[i].state, lights[i].brightness);
    }
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Turn on some lights
    turn_on(0);
    turn_on(3);
    turn_on(5);

    // Set the brightness of some lights
    set_brightness(0, 50);
    set_brightness(3, 100);
    set_brightness(5, 25);

    // Print the status of all lights
    print_lights();

    return 0;
}