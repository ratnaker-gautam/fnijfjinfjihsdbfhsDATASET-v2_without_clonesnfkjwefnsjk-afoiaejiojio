//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of lights
#define NUM_LIGHTS 5

// Define the states of the lights
typedef enum {
    OFF,
    ON
} light_state_t;

// Define the structure of a light
typedef struct {
    light_state_t state;
    int brightness;
} light_t;

// Create an array of lights
light_t lights[NUM_LIGHTS];

// Initialize the lights
void initialize_lights()
{
    for (int i = 0; i < NUM_LIGHTS; i++)
    {
        lights[i].state = OFF;
        lights[i].brightness = 0;
    }
}

// Turn on a light
void turn_on_light(int light_number)
{
    if (light_number < 0 || light_number >= NUM_LIGHTS)
    {
        printf("Invalid light number\n");
        return;
    }

    lights[light_number].state = ON;
}

// Turn off a light
void turn_off_light(int light_number)
{
    if (light_number < 0 || light_number >= NUM_LIGHTS)
    {
        printf("Invalid light number\n");
        return;
    }

    lights[light_number].state = OFF;
}

// Set the brightness of a light
void set_brightness(int light_number, int brightness)
{
    if (light_number < 0 || light_number >= NUM_LIGHTS)
    {
        printf("Invalid light number\n");
        return;
    }

    if (brightness < 0 || brightness > 100)
    {
        printf("Invalid brightness level\n");
        return;
    }

    lights[light_number].brightness = brightness;
}

// Get the state of a light
light_state_t get_light_state(int light_number)
{
    if (light_number < 0 || light_number >= NUM_LIGHTS)
    {
        printf("Invalid light number\n");
        return -1;
    }

    return lights[light_number].state;
}

// Get the brightness of a light
int get_light_brightness(int light_number)
{
    if (light_number < 0 || light_number >= NUM_LIGHTS)
    {
        printf("Invalid light number\n");
        return -1;
    }

    return lights[light_number].brightness;
}

// Main function
int main()
{
    // Initialize the lights
    initialize_lights();

    // Turn on light 1
    turn_on_light(1);

    // Set the brightness of light 2 to 50%
    set_brightness(2, 50);

    // Turn off light 3
    turn_off_light(3);

    // Print the state of all the lights
    for (int i = 0; i < NUM_LIGHTS; i++)
    {
        printf("Light %d: ", i + 1);

        if (get_light_state(i) == ON)
        {
            printf("ON, ");
        }
        else
        {
            printf("OFF, ");
        }

        printf("Brightness: %d\n", get_light_brightness(i));
    }

    return 0;
}