//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: peaceful
// Peaceful Smart Home Light Control

#include <stdio.h>
#include <stdlib.h>

// Light states
enum light_state { OFF, ON, DIMMED };

// Light struct
struct light {
    enum light_state state;
    int brightness;
};

// Function to toggle the light state
void toggle_light(struct light *light) {
    switch (light->state) {
        case OFF:
            light->state = ON;
            break;
        case ON:
            light->state = OFF;
            break;
        case DIMMED:
            light->state = ON;
            break;
    }
}

// Function to dim the light
void dim_light(struct light *light, int brightness) {
    if (brightness >= 0 && brightness <= 100) {
        light->state = DIMMED;
        light->brightness = brightness;
    }
}

// Function to print the light status
void print_light_status(struct light light) {
    switch (light.state) {
        case OFF:
            printf("Light is off\n");
            break;
        case ON:
            printf("Light is on\n");
            break;
        case DIMMED:
            printf("Light is dimmed to %d%%\n", light.brightness);
            break;
    }
}

// Main function
int main() {
    // Create a light
    struct light my_light = { .state = OFF, .brightness = 0 };

    // Toggle the light
    toggle_light(&my_light);
    print_light_status(my_light);

    // Dim the light
    dim_light(&my_light, 50);
    print_light_status(my_light);

    // Turn off the light
    toggle_light(&my_light);
    print_light_status(my_light);

    return 0;
}