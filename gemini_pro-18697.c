//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Define the traffic light states
#define RED     0
#define YELLOW  1
#define GREEN   2

// Define the traffic light colors
#define COLOR_RED   "\033[31mRED\033[0m"
#define COLOR_YELLOW    "\033[33mYELLOW\033[0m"
#define COLOR_GREEN  "\033[32mGREEN\033[0m"

// Define the traffic light duration (in seconds)
#define RED_DURATION    10
#define YELLOW_DURATION   2
#define GREEN_DURATION  15

// Initialize the traffic light state
int traffic_light_state = RED;

// Initialize the traffic light timer
int traffic_light_timer = 0;

int main() {
    // Main loop
    while (1) {
        // Update the traffic light timer
        traffic_light_timer++;

        // Check if the traffic light timer has expired
        if (traffic_light_timer >= RED_DURATION && traffic_light_state == RED) {
            // Switch to the YELLOW state
            traffic_light_state = YELLOW;
            traffic_light_timer = 0;
        } else if (traffic_light_timer >= YELLOW_DURATION && traffic_light_state == YELLOW) {
            // Switch to the GREEN state
            traffic_light_state = GREEN;
            traffic_light_timer = 0;
        } else if (traffic_light_timer >= GREEN_DURATION && traffic_light_state == GREEN) {
            // Switch to the RED state
            traffic_light_state = RED;
            traffic_light_timer = 0;
        }

        // Display the traffic light state
        printf("Traffic light state: %s\n", traffic_light_state == RED ? COLOR_RED : traffic_light_state == YELLOW ? COLOR_YELLOW : COLOR_GREEN);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}