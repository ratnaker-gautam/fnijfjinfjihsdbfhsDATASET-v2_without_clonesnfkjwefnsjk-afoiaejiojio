//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Define the light states
enum light_state {
    OFF,
    ON,
    DIM
};

// Define the light commands
enum light_command {
    TURN_OFF,
    TURN_ON,
    DIM_UP,
    DIM_DOWN
};

// Create a struct to represent a light
struct light {
    enum light_state state;
    int brightness;
};

// Create a function to initialize a light
void init_light(struct light *light) {
    light->state = OFF;
    light->brightness = 0;
}

// Create a function to turn a light on
void turn_on(struct light *light) {
    light->state = ON;
    light->brightness = 100;
}

// Create a function to turn a light off
void turn_off(struct light *light) {
    light->state = OFF;
    light->brightness = 0;
}

// Create a function to dim a light up
void dim_up(struct light *light) {
    if (light->brightness < 100) {
        light->brightness += 10;
    }
}

// Create a function to dim a light down
void dim_down(struct light *light) {
    if (light->brightness > 0) {
        light->brightness -= 10;
    }
}

// Create a function to process a light command
void process_command(struct light *light, enum light_command command) {
    switch (command) {
        case TURN_OFF:
            turn_off(light);
            break;
        case TURN_ON:
            turn_on(light);
            break;
        case DIM_UP:
            dim_up(light);
            break;
        case DIM_DOWN:
            dim_down(light);
            break;
    }
}

// Create a function to print the state of a light
void print_light(struct light *light) {
    switch (light->state) {
        case OFF:
            printf("The light is off.\n");
            break;
        case ON:
            printf("The light is on.\n");
            break;
        case DIM:
            printf("The light is dimmed to %d%%.\n", light->brightness);
            break;
    }
}

// Create a main function
int main() {
    // Create a light
    struct light light;

    // Initialize the light
    init_light(&light);

    // Process a command
    process_command(&light, TURN_ON);

    // Print the state of the light
    print_light(&light);

    return 0;
}