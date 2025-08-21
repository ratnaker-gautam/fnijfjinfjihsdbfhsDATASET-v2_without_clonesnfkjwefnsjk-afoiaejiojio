//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

// Define the number of lights in the house
#define NUM_LIGHTS 7

// Define the initial state of each light
int light_states[NUM_LIGHTS] = {0, 1, 0, 1, 0, 0, 1};

// Define the surrealist art style
#define SURREALIST_ART_STYLE 0

// Define the function to turn on a light
void turn_on_light(int light_index) {
    printf("Turning on light %d...\n", light_index);
    light_states[light_index] = 1;
}

// Define the function to turn off a light
void turn_off_light(int light_index) {
    printf("Turning off light %d...\n", light_index);
    light_states[light_index] = 0;
}

// Define the function to toggle a light
void toggle_light(int light_index) {
    if (light_states[light_index] == 0) {
        turn_on_light(light_index);
    } else {
        turn_off_light(light_index);
    }
}

// Define the function to print the current state of all lights
void print_light_states() {
    printf("Current state of lights:\n");
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (light_states[i] == 0) {
            printf("Light %d is off.\n", i);
        } else {
            printf("Light %d is on.\n", i);
        }
    }
}

// Define the surrealist art style function
void surrealist_art_style() {
    printf("Surrealist art style:\n");
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (light_states[i] == 0) {
            printf("Light %d is a glowing mushroom.\n", i);
        } else {
            printf("Light %d is a floating jellyfish.\n", i);
        }
    }
}

// Define the main function
int main() {
    // Initialize the lights
    for (int i = 0; i < NUM_LIGHTS; i++) {
        light_states[i] = rand() % 2;
    }

    // Print the initial state of all lights
    print_light_states();

    // Turn on light 3
    turn_on_light(3);

    // Print the current state of all lights
    print_light_states();

    // Toggle light 5
    toggle_light(5);

    // Print the current state of all lights
    print_light_states();

    // Turn off light 2
    turn_off_light(2);

    // Print the current state of all lights
    print_light_states();

    // Apply surrealist art style
    surrealist_art_style();

    // Print the current state of all lights
    print_light_states();

    return 0;
}