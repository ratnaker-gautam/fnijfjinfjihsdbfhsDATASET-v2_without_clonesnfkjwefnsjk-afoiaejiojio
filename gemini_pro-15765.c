//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Declare the states of the traffic light
enum traffic_light_state {
    RED,
    YELLOW,
    GREEN
};

// Initialize the traffic light to RED
enum traffic_light_state state = RED;

int main() {
    // Set the interval for the traffic light to change states
    int interval = 5;

    // Run the traffic light controller forever
    while (1) {
        // Check the current state of the traffic light
        switch (state) {
            case RED:
                // Display RED light
                printf("RED\n");
                // Sleep for the interval
                sleep(interval);
                // Change the state to YELLOW
                state = YELLOW;
                break;
            case YELLOW:
                // Display YELLOW light
                printf("YELLOW\n");
                // Sleep for the interval
                sleep(interval);
                // Change the state to GREEN
                state = GREEN;
                break;
            case GREEN:
                // Display GREEN light
                printf("GREEN\n");
                // Sleep for the interval
                sleep(interval);
                // Change the state to RED
                state = RED;
                break;
        }
    }

    return 0;
}