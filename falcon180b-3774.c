//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>

// Define the states of the traffic light
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 15

// Define the global state variable
int state = RED_LIGHT;

// Define the signal handler function
void handle_signal(int signum) {
    if (signum == SIGINT) {
        printf("Exiting program...\n");
        state = RED_LIGHT;
        exit(0);
    }
}

// Define the main function
int main() {
    // Set up the signal handler
    signal(SIGINT, handle_signal);

    // Seed the random number generator
    srand(time(NULL));

    // Loop indefinitely
    while (1) {
        // Print the current state of the traffic light
        printf("Current state: ");
        switch (state) {
            case RED_LIGHT:
                printf("red\n");
                break;
            case YELLOW_LIGHT:
                printf("yellow\n");
                break;
            case GREEN_LIGHT:
                printf("green\n");
                break;
            default:
                printf("unknown\n");
                break;
        }

        // Wait for a random duration between 1 and 2 seconds
        usleep(rand() % 2000000);

        // Change the state of the traffic light
        switch (state) {
            case RED_LIGHT:
                state = GREEN_LIGHT;
                break;
            case YELLOW_LIGHT:
                state = RED_LIGHT;
                break;
            case GREEN_LIGHT:
                state = YELLOW_LIGHT;
                break;
            default:
                state = RED_LIGHT;
                break;
        }
    }

    return 0;
}