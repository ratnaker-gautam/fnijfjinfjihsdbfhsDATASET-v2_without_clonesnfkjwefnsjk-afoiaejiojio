//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light durations
#define RED_DURATION 30
#define YELLOW_DURATION 5
#define GREEN_DURATION 45

// Main function
int main() {
    // Initialize the traffic light state
    int state = RED;

    // Initialize the traffic light timer
    int timer = RED_DURATION;

    // Main loop
    while (1) {
        // Update the timer
        timer--;

        // Change the traffic light state if the timer has expired
        if (timer == 0) {
            switch (state) {
                case RED:
                    state = GREEN;
                    timer = GREEN_DURATION;
                    break;
                case GREEN:
                    state = YELLOW;
                    timer = YELLOW_DURATION;
                    break;
                case YELLOW:
                    state = RED;
                    timer = RED_DURATION;
                    break;
            }
        }

        // Print the traffic light state
        switch (state) {
            case RED:
                printf("Red light\n");
                break;
            case YELLOW:
                printf("Yellow light\n");
                break;
            case GREEN:
                printf("Green light\n");
                break;
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}