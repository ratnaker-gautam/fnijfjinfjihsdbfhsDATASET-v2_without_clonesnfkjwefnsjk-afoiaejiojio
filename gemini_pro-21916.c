//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    // Define the states of the traffic light
    enum state { RED, YELLOW, GREEN };

    // Initialize the traffic light state to RED
    enum state current_state = RED;

    // Define the duration of each state in seconds
    int red_duration = 30;
    int yellow_duration = 5;
    int green_duration = 20;

    // Main loop of the traffic light controller
    while (1) {
        // Display the current state of the traffic light
        switch (current_state) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
        }

        // Wait for the current state to expire
        sleep(5);

        // Transition to the next state
        switch (current_state) {
            case RED:
                current_state = YELLOW;
                break;
            case YELLOW:
                current_state = GREEN;
                break;
            case GREEN:
                current_state = RED;
                break;
        }
    }

    return 0;
}