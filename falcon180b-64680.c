//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the light states
#define RED 1
#define YELLOW 2
#define GREEN 3

// Define the time intervals
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 20

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize current state to red
    int current_state = RED;

    // Loop indefinitely
    while (1) {
        // Print the current state
        printf("Current state: ");
        switch (current_state) {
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

        // Wait for the appropriate time interval
        switch (current_state) {
            case RED:
                sleep(RED_TIME);
                break;
            case YELLOW:
                sleep(YELLOW_TIME);
                break;
            case GREEN:
                sleep(GREEN_TIME);
                break;
        }

        // Randomly change the state
        int next_state = rand() % 3;
        while (next_state == current_state) {
            next_state = rand() % 3;
        }
        current_state = next_state;
    }

    return 0;
}