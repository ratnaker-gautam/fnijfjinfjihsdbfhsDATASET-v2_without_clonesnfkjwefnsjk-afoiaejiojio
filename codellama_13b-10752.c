//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: multivariable
// Smart Home Light Control

#include <stdio.h>
#include <stdlib.h>

#define NUM_LIGHTS 5
#define LIGHT_ON 1
#define LIGHT_OFF 0

// Define the lights
struct Light {
    int id;
    int state;
    int brightness;
};

// Define the light array
struct Light lights[NUM_LIGHTS] = {
    {1, LIGHT_OFF, 0},
    {2, LIGHT_OFF, 0},
    {3, LIGHT_OFF, 0},
    {4, LIGHT_OFF, 0},
    {5, LIGHT_OFF, 0}
};

// Define the functions
void print_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d: %s\n", lights[i].id, lights[i].state ? "ON" : "OFF");
    }
}

void turn_light_on(int id) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].id == id) {
            lights[i].state = LIGHT_ON;
        }
    }
}

void turn_light_off(int id) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].id == id) {
            lights[i].state = LIGHT_OFF;
        }
    }
}

void set_brightness(int id, int brightness) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].id == id) {
            lights[i].brightness = brightness;
        }
    }
}

int main() {
    print_lights();

    // Turn light 1 on
    turn_light_on(1);
    print_lights();

    // Turn light 2 off
    turn_light_off(2);
    print_lights();

    // Set brightness of light 3 to 50%
    set_brightness(3, 50);
    print_lights();

    return 0;
}