//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: surprised
// Welcome to the Smart Home Light Control Center!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the types of lights in your home
enum light_type {
    LIGHT_TYPE_ON,
    LIGHT_TYPE_OFF,
    LIGHT_TYPE_DIM
};

// Create a struct to represent a light
typedef struct light {
    enum light_type type;
    int brightness;
} light_t;

// Create an array of lights to represent your home's lighting system
light_t lights[10];

// Initialize the lights in your home
void init_lights() {
    for (int i = 0; i < 10; i++) {
        lights[i].type = LIGHT_TYPE_OFF;
        lights[i].brightness = 0;
    }
}

// Turn on a light
void turn_on_light(int light_index) {
    if (light_index < 0 || light_index >= 10) {
        printf("Invalid light index: %d\n", light_index);
        return;
    }

    lights[light_index].type = LIGHT_TYPE_ON;
    lights[light_index].brightness = 100;
    printf("Light %d turned on!\n", light_index);
}

// Turn off a light
void turn_off_light(int light_index) {
    if (light_index < 0 || light_index >= 10) {
        printf("Invalid light index: %d\n", light_index);
        return;
    }

    lights[light_index].type = LIGHT_TYPE_OFF;
    lights[light_index].brightness = 0;
    printf("Light %d turned off!\n", light_index);
}

// Dim a light
void dim_light(int light_index, int brightness) {
    if (light_index < 0 || light_index >= 10) {
        printf("Invalid light index: %d\n", light_index);
        return;
    }

    if (brightness < 0 || brightness > 100) {
        printf("Invalid brightness: %d\n", brightness);
        return;
    }

    lights[light_index].type = LIGHT_TYPE_DIM;
    lights[light_index].brightness = brightness;
    printf("Light %d dimmed to %d%%\n", light_index, brightness);
}

// Print the status of all lights
void print_lights_status() {
    printf("Light Status:\n");
    for (int i = 0; i < 10; i++) {
        printf("Light %d: ", i);
        switch (lights[i].type) {
            case LIGHT_TYPE_ON:
                printf("ON (%d%%)\n", lights[i].brightness);
                break;
            case LIGHT_TYPE_OFF:
                printf("OFF\n");
                break;
            case LIGHT_TYPE_DIM:
                printf("DIM (%d%%)\n", lights[i].brightness);
                break;
        }
    }
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Turn on light 1
    turn_on_light(1);

    // Dim light 3 to 50%
    dim_light(3, 50);

    // Turn off light 5
    turn_off_light(5);

    // Print the status of all lights
    print_lights_status();

    return 0;
}