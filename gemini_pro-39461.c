//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    // Set up the traffic light states
    int state = RED;
    int next_state = GREEN;
    int time_remaining = 60;

    // Main loop
    while (1) {
        // Display the current state
        switch (state) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
        }

        // Decrement the time remaining
        time_remaining--;

        // Check if the time remaining is up
        if (time_remaining == 0) {
            // Move to the next state
            state = next_state;

            // Reset the time remaining
            if (state == RED) {
                time_remaining = 60;
            } else if (state == YELLOW) {
                time_remaining = 5;
            } else if (state == GREEN) {
                time_remaining = 60;
            }
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}