//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time intervals for each light
#define RED_LIGHT_INTERVAL 10
#define YELLOW_LIGHT_INTERVAL 5
#define GREEN_LIGHT_INTERVAL 15

// Define the number of times the lights should change
#define NUM_CYCLES 10

// Define the number of seconds to wait between cycles
#define WAIT_TIME 3

void change_lights(int *current_light, int *next_light) {
    // Switch the lights
    *current_light =!*current_light;
    *next_light =!*next_light;

    // Print the new light configuration
    printf("Current light: %s\n", *current_light? "red" : "green");
    printf("Next light: %s\n", *next_light? "red" : "green");
}

void wait(int seconds) {
    // Wait for a specified amount of time
    sleep(seconds);
}

int main() {
    // Initialize the lights
    int current_light = 0;
    int next_light = 1;

    // Loop through the cycles
    for (int i = 0; i < NUM_CYCLES; i++) {
        // Print the current light configuration
        printf("Current light: %s\n", current_light? "red" : "green");
        printf("Next light: %s\n", next_light? "red" : "green");

        // Wait for the current light interval
        wait(RED_LIGHT_INTERVAL);

        // Change the lights
        change_lights(&current_light, &next_light);

        // Wait for the next light interval
        wait(YELLOW_LIGHT_INTERVAL);

        // Change the lights again
        change_lights(&current_light, &next_light);

        // Wait for the next light interval
        wait(GREEN_LIGHT_INTERVAL);
    }

    // Wait for a few seconds before exiting
    wait(WAIT_TIME);

    return 0;
}