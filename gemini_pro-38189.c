//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: statistical
/* Smart Home Light Control System Example in C */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the states of the light
typedef enum {
    OFF,
    ON,
    DIM
} light_state_t;

// Define the commands for the light
typedef enum {
    TURN_ON,
    TURN_OFF,
    DIM_UP,
    DIM_DOWN
} light_command_t;

// Define the structure of the light
typedef struct {
    light_state_t state;
    int brightness;
} light_t;

// Initialize the light
light_t light = {
    .state = OFF,
    .brightness = 0
};

// Function to handle the light commands
void handle_command(light_command_t command) {
    switch (command) {
        case TURN_ON:
            light.state = ON;
            light.brightness = 100;
            break;
        case TURN_OFF:
            light.state = OFF;
            light.brightness = 0;
            break;
        case DIM_UP:
            if (light.brightness < 100) {
                light.brightness += 10;
            }
            break;
        case DIM_DOWN:
            if (light.brightness > 0) {
                light.brightness -= 10;
            }
            break;
    }
}

// Function to get the current state of the light
light_state_t get_light_state() {
    return light.state;
}

// Function to get the current brightness of the light
int get_light_brightness() {
    return light.brightness;
}

// Main function
int main() {
    // Initialize the light commands
    light_command_t commands[] = {
        TURN_ON,
        DIM_UP,
        DIM_UP,
        DIM_UP,
        DIM_DOWN,
        DIM_DOWN,
        TURN_OFF
    };

    // Handle the light commands
    for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        handle_command(commands[i]);
    }

    // Get the current state of the light
    light_state_t state = get_light_state();

    // Get the current brightness of the light
    int brightness = get_light_brightness();

    // Print the current state and brightness of the light
    printf("Current light state: %s\n", state == ON ? "ON" : (state == OFF ? "OFF" : "DIM"));
    printf("Current light brightness: %d%%\n", brightness);

    return 0;
}