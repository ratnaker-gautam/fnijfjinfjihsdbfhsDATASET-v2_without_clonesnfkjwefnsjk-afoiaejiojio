//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: Sherlock Holmes
// A unique C Smart home light control example program in a Sherlock Holmes style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the number of lights in the home
#define NUM_LIGHTS 3

// Define the structure for a light
typedef struct {
    char* name;
    int state;
} Light;

// Define the array of lights
Light lights[NUM_LIGHTS];

// Initialize the lights
void initialize_lights() {
    // Initialize the first light
    lights[0].name = "Kitchen";
    lights[0].state = 0;

    // Initialize the second light
    lights[1].name = "Living Room";
    lights[1].state = 0;

    // Initialize the third light
    lights[2].name = "Bedroom";
    lights[2].state = 0;
}

// Turn a light on or off
void toggle_light(int index) {
    // Check if the index is valid
    if (index < 0 || index >= NUM_LIGHTS) {
        printf("Invalid index: %d\n", index);
        return;
    }

    // Toggle the light
    lights[index].state = !lights[index].state;

    // Print the new state of the light
    printf("Light %s is now %s\n", lights[index].name, lights[index].state ? "on" : "off");
}

// Get the state of a light
int get_light_state(int index) {
    // Check if the index is valid
    if (index < 0 || index >= NUM_LIGHTS) {
        printf("Invalid index: %d\n", index);
        return -1;
    }

    // Return the state of the light
    return lights[index].state;
}

// Set the state of a light
void set_light_state(int index, int state) {
    // Check if the index is valid
    if (index < 0 || index >= NUM_LIGHTS) {
        printf("Invalid index: %d\n", index);
        return;
    }

    // Set the state of the light
    lights[index].state = state;

    // Print the new state of the light
    printf("Light %s is now %s\n", lights[index].name, lights[index].state ? "on" : "off");
}

// Print the state of all lights
void print_light_states() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %s is %s\n", lights[i].name, lights[i].state ? "on" : "off");
    }
}

int main() {
    // Initialize the lights
    initialize_lights();

    // Print the initial state of all lights
    print_light_states();

    // Toggle the state of the first light
    toggle_light(0);

    // Print the state of the first light
    printf("Light 0 is %s\n", get_light_state(0) ? "on" : "off");

    // Set the state of the second light to on
    set_light_state(1, 1);

    // Print the state of all lights
    print_light_states();

    // Toggle the state of the third light
    toggle_light(2);

    // Print the state of the third light
    printf("Light 2 is %s\n", get_light_state(2) ? "on" : "off");

    return 0;
}