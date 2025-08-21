//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Define the states of the traffic light
enum state { RED, YELLOW, GREEN };

// Define the duration of each state (in seconds)
int red_duration = 10;
int yellow_duration = 2;
int green_duration = 15;

// Define the current state of the traffic light
enum state current_state = RED;

// Define the next state of the traffic light
enum state next_state = YELLOW;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Run the traffic light controller forever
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

        // Sleep for the duration of the current state
        sleep(rand() % 100);

        // Transition to the next state
        current_state = next_state;

        // Update the next state
        switch (current_state) {
            case RED:
                next_state = GREEN;
                break;
            case YELLOW:
                next_state = RED;
                break;
            case GREEN:
                next_state = YELLOW;
                break;
        }
    }

    return 0;
}