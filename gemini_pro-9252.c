//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the traffic light states
typedef enum {
    RED,
    YELLOW,
    GREEN
} traffic_light_state;

// Define the traffic light timing
const int RED_DURATION = 3;
const int YELLOW_DURATION = 1;
const int GREEN_DURATION = 5;

// Define the pedestrian button states
typedef enum {
    NOT_PRESSED,
    PRESSED
} pedestrian_button_state;

// Main function
int main() {
    // Initialize the traffic light state
    traffic_light_state traffic_light_state = RED;

    // Initialize the pedestrian button state
    pedestrian_button_state pedestrian_button_state = NOT_PRESSED;

    // Main loop
    while (true) {
        // Check the pedestrian button state
        if (pedestrian_button_state == PRESSED) {
            // If the pedestrian button is pressed, turn the traffic light to yellow
            traffic_light_state = YELLOW;

            // Wait for the yellow duration
            sleep(YELLOW_DURATION);

            // Turn the traffic light to red
            traffic_light_state = RED;
        }

        // Check the traffic light state
        switch (traffic_light_state) {
            case RED:
                // If the traffic light is red, wait for the red duration
                sleep(RED_DURATION);

                // Turn the traffic light to green
                traffic_light_state = GREEN;
                break;

            case YELLOW:
                // If the traffic light is yellow, wait for the yellow duration
                sleep(YELLOW_DURATION);

                // Turn the traffic light to red
                traffic_light_state = RED;
                break;

            case GREEN:
                // If the traffic light is green, wait for the green duration
                sleep(GREEN_DURATION);

                // Turn the traffic light to yellow
                traffic_light_state = YELLOW;
                break;
        }
    }

    return 0;
}