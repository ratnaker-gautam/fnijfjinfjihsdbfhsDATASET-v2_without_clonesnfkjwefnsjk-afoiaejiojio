//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Traffic light states
enum state { RED, YELLOW, GREEN };

// Current state
enum state current_state = RED;

// Time spent in each state (in seconds)
int red_time = 10;
int yellow_time = 5;
int green_time = 15;

int main() {
    // Initialize the traffic light
    printf("Initializing the traffic light...\n");
    srand(time(NULL)); // Seed the random number generator

    // Main loop
    while (1) {
        // Check the current state
        switch (current_state) {
            case RED:
                printf("The traffic light is currently RED.\n");
                // Wait for red_time seconds
                sleep(red_time);

                // Transition to yellow state
                current_state = YELLOW;
                break;

            case YELLOW:
                printf("The traffic light is currently YELLOW.\n");
                // Wait for yellow_time seconds
                sleep(yellow_time);

                // Transition to green state
                current_state = GREEN;
                break;

            case GREEN:
                printf("The traffic light is currently GREEN.\n");
                // Wait for green_time seconds
                sleep(green_time);

                // Transition to red state
                current_state = RED;
                break;
        }
    }

    return 0;
}