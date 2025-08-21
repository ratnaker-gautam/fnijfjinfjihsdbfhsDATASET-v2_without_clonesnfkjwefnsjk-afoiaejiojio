//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: introspective
/*
 * A unique C Smart home light control example program in an introspective style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights and the maximum length of a light name
#define MAX_LIGHTS 10
#define MAX_NAME_LEN 32

// Define the light structure
typedef struct {
    char name[MAX_NAME_LEN];
    int state; // 0 = off, 1 = on
} Light;

// Define the function to print the state of a light
void print_light_state(Light light) {
    printf("%s is %s\n", light.name, (light.state ? "on" : "off"));
}

// Define the function to turn a light on
void turn_light_on(Light* light) {
    light->state = 1;
}

// Define the function to turn a light off
void turn_light_off(Light* light) {
    light->state = 0;
}

// Define the function to toggle a light
void toggle_light(Light* light) {
    light->state = !light->state;
}

// Define the function to print the state of all lights
void print_all_lights(Light* lights, int num_lights) {
    for (int i = 0; i < num_lights; i++) {
        print_light_state(lights[i]);
    }
}

int main() {
    // Initialize the lights
    Light lights[MAX_LIGHTS] = {
        {"Kitchen Light", 0},
        {"Living Room Light", 0},
        {"Bedroom Light", 0},
        {"Hallway Light", 0},
        {"Bathroom Light", 0},
        {"Study Light", 0},
        {"Dining Room Light", 0},
        {"Garage Light", 0},
        {"Backyard Light", 0},
        {"Front Yard Light", 0},
    };

    // Print the initial state of all lights
    print_all_lights(lights, MAX_LIGHTS);

    // Turn on the Kitchen Light
    turn_light_on(&lights[0]);
    print_light_state(lights[0]);

    // Turn off the Living Room Light
    turn_light_off(&lights[1]);
    print_light_state(lights[1]);

    // Toggle the Bedroom Light
    toggle_light(&lights[2]);
    print_light_state(lights[2]);

    // Print the final state of all lights
    print_all_lights(lights, MAX_LIGHTS);

    return 0;
}