//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the state of the light
enum light_state {
    OFF,
    ON
};

// Define the possible commands
enum command {
    TURN_ON,
    TURN_OFF,
    TOGGLE
};

// Create a structure to represent the light
struct light {
    enum light_state state;
};

// Create a function to turn the light on
void turn_on(struct light *light) {
    light->state = ON;
}

// Create a function to turn the light off
void turn_off(struct light *light) {
    light->state = OFF;
}

// Create a function to toggle the light
void toggle(struct light *light) {
    light->state = (light->state == ON) ? OFF : ON;
}

// Create a function to process a command
void process_command(struct light *light, enum command command) {
    switch (command) {
        case TURN_ON:
            turn_on(light);
            break;
        case TURN_OFF:
            turn_off(light);
            break;
        case TOGGLE:
            toggle(light);
            break;
    }
}

// Create a main function
int main() {
    // Create a light
    struct light light;

    // Initialize the light to off
    light.state = OFF;

    // Process a series of commands
    process_command(&light, TURN_ON);
    process_command(&light, TOGGLE);
    process_command(&light, TURN_OFF);

    // Print the state of the light
    printf("The light is %s\n", light.state == ON ? "on" : "off");

    return 0;
}