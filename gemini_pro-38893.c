//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

// Define the maximum number of lights in a home.
#define MAX_LIGHTS 10

// Define the states of a light.
enum light_state {
    OFF,
    ON,
    DIMMED
};

// Define the structure of a light.
struct light {
    uint8_t id;
    char *name;
    enum light_state state;
    uint8_t brightness;
};

// Create an array of lights.
struct light lights[MAX_LIGHTS];

// Initialize the lights.
void init_lights()
{
    for (uint8_t i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].name = NULL;
        lights[i].state = OFF;
        lights[i].brightness = 0;
    }
}

// Turn on a light.
void turn_on(struct light *light)
{
    light->state = ON;
}

// Turn off a light.
void turn_off(struct light *light)
{
    light->state = OFF;
}

// Dim a light.
void dim(struct light *light, uint8_t brightness)
{
    light->state = DIMMED;
    light->brightness = brightness;
}

// Get the state of a light.
enum light_state get_state(struct light *light)
{
    return light->state;
}

// Get the brightness of a light.
uint8_t get_brightness(struct light *light)
{
    return light->brightness;
}

// Print the status of a light.
void print_light(struct light *light)
{
    printf("Light %d: %s, %s, brightness: %d\n", light->id, light->name, light->state == ON ? "ON" : "OFF", light->brightness);
}

// Main function.
int main()
{
    // Initialize the lights.
    init_lights();

    // Turn on the first light.
    turn_on(&lights[0]);

    // Dim the second light.
    dim(&lights[1], 50);

    // Print the status of all lights.
    for (uint8_t i = 0; i < MAX_LIGHTS; i++) {
        print_light(&lights[i]);
    }

    return 0;
}