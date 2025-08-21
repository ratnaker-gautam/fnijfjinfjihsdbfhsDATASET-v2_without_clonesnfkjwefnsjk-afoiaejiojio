//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Enum for the light colors
enum light_color {
    RED,
    YELLOW,
    GREEN
};

// Enum for the light states
enum light_state {
    WAITING,
    ON,
    OFF
};

// Struct for the traffic light
struct traffic_light {
    enum light_color color;
    enum light_state state;
    int time_left;
};

// Function to initialize the traffic light
void init_traffic_light(struct traffic_light *light, enum light_color color) {
    light->color = color;
    light->state = WAITING;
    light->time_left = 0;
}

// Function to change the light's color
void change_light_color(struct traffic_light *light, enum light_color color) {
    light->color = color;
}

// Function to turn the light on
void turn_light_on(struct traffic_light *light) {
    light->state = ON;
}

// Function to turn the light off
void turn_light_off(struct traffic_light *light) {
    light->state = OFF;
}

// Function to update the traffic light
void update_traffic_light(struct traffic_light *light) {
    // If the light is on
    if (light->state == ON) {
        // Decrement the time left
        light->time_left--;

        // If the time left is 0
        if (light->time_left == 0) {
            // Turn the light off
            turn_light_off(light);
        }
    }
}

// Function to simulate the traffic light
void simulate_traffic_light(struct traffic_light *light) {
    // Initialize the traffic light
    init_traffic_light(light, RED);

    // Loop forever
    while (true) {
        // Update the traffic light
        update_traffic_light(light);

        // Check if the light is waiting
        if (light->state == WAITING) {
            // Generate a random time for the light to stay on
            light->time_left = rand() % 10 + 1;

            // Turn the light on
            turn_light_on(light);
        }

        // Print the light's color
        printf("%s\n", light->color == RED ? "RED" : (light->color == YELLOW ? "YELLOW" : "GREEN"));

        // Sleep for 1 second
        sleep(1);
    }
}

// Main function
int main() {
    // Create the traffic light
    struct traffic_light light;

    // Simulate the traffic light
    simulate_traffic_light(&light);

    return 0;
}