//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Define the signal numbers
#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

// Define the time intervals in seconds
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15

// Define the global variables
int current_light = RED_LIGHT;
int timer = 0;

// Define the signal handler function
void signal_handler(int signum) {
    if (signum == SIGALRM) {
        switch (current_light) {
            case RED_LIGHT:
                current_light = YELLOW_LIGHT;
                printf("Switching to yellow light...\n");
                break;
            case YELLOW_LIGHT:
                current_light = GREEN_LIGHT;
                printf("Switching to green light...\n");
                break;
            case GREEN_LIGHT:
                current_light = RED_LIGHT;
                printf("Switching to red light...\n");
                break;
        }
        timer = 0;
    }
}

// Define the main function
int main() {
    // Set the signal handler
    signal(SIGALRM, signal_handler);

    // Set the time interval for the first signal
    alarm(RED_TIME);

    // Start the loop
    while (1) {
        // Wait for the next signal
        pause();

        // Print the current light
        switch (current_light) {
            case RED_LIGHT:
                printf("The current light is red.\n");
                break;
            case YELLOW_LIGHT:
                printf("The current light is yellow.\n");
                break;
            case GREEN_LIGHT:
                printf("The current light is green.\n");
                break;
        }

        // Start the timer for the next signal
        timer++;
        if (timer >= RED_TIME) {
            alarm(RED_TIME);
        } else if (timer >= YELLOW_TIME) {
            alarm(YELLOW_TIME);
        } else if (timer >= GREEN_TIME) {
            alarm(GREEN_TIME);
        }
    }

    return 0;
}