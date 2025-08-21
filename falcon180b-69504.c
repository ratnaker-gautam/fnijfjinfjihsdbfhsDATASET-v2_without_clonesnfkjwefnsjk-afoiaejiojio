//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: irregular
#include <stdio.h>

// Define the number of lights
#define NUM_LIGHTS 5

// Define the status of each light
#define LIGHT_OFF 0
#define LIGHT_ON 1

// Define the initial status of each light
int light_status[NUM_LIGHTS] = { LIGHT_OFF, LIGHT_ON, LIGHT_ON, LIGHT_OFF, LIGHT_OFF };

// Define the function to toggle the status of a light
void toggle_light(int light_num) {
    if (light_status[light_num] == LIGHT_ON) {
        light_status[light_num] = LIGHT_OFF;
        printf("Light %d turned off.\n", light_num + 1);
    } else {
        light_status[light_num] = LIGHT_ON;
        printf("Light %d turned on.\n", light_num + 1);
    }
}

// Define the function to turn on all lights
void turn_on_all_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        light_status[i] = LIGHT_ON;
        printf("Light %d turned on.\n", i + 1);
    }
}

// Define the function to turn off all lights
void turn_off_all_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        light_status[i] = LIGHT_OFF;
        printf("Light %d turned off.\n", i + 1);
    }
}

// Define the function to print the status of all lights
void print_light_status() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (light_status[i] == LIGHT_ON) {
            printf("Light %d is on.\n", i + 1);
        } else {
            printf("Light %d is off.\n", i + 1);
        }
    }
}

int main() {
    // Test the functions
    toggle_light(0);
    toggle_light(2);
    toggle_light(4);
    turn_on_all_lights();
    turn_off_all_lights();
    print_light_status();

    return 0;
}