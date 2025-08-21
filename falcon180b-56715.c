//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time for each light
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15

// Define the light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the light state variables
int current_light = RED;
int next_light = GREEN;
int light_change_time = RED_TIME;
int pedestrian_time = 0;

void change_light() {
    // Change the light state
    current_light = next_light;
    next_light = (current_light + 1) % 3;

    // Reset the light change timer
    light_change_time = (current_light == RED)? RED_TIME : YELLOW_TIME;
}

void pedestrian_button_pressed() {
    // Add pedestrian time to the current light state
    pedestrian_time = (current_light == RED)? RED_TIME : YELLOW_TIME;
}

void light_cycle() {
    // Change the light state
    change_light();

    // Print the current light state
    printf("Current light: ");
    switch (current_light) {
        case RED:
            printf("red\n");
            break;
        case YELLOW:
            printf("yellow\n");
            break;
        case GREEN:
            printf("green\n");
            break;
    }

    // Wait for the light change time
    sleep(light_change_time);

    // Check if the pedestrian button was pressed
    if (pedestrian_time > 0) {
        // Wait for the pedestrian time
        sleep(pedestrian_time);
    }
}

int main() {
    srand(time(NULL));

    // Initialize the light state
    current_light = RED;
    next_light = GREEN;
    light_change_time = RED_TIME;
    pedestrian_time = 0;

    // Start the light cycle
    while (1) {
        light_cycle();
    }

    return 0;
}