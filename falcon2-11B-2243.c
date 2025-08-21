//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define signal handler for SIGINT
void sigint_handler(int signal) {
    printf("Stopping traffic light controller\n");
    exit(0);
}

// Define traffic light colors
#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
    // Set up signal handler for SIGINT
    signal(SIGINT, sigint_handler);

    // Initialize traffic lights
    int trafficLights[3] = {0}; // Array of traffic light states

    // Start traffic light controller loop
    while (1) {
        // Set green light
        trafficLights[0] = GREEN;
        printf("Green light\n");

        // Delay for a random amount of time
        sleep(rand() % 10);

        // Set yellow light
        trafficLights[1] = YELLOW;
        printf("Yellow light\n");

        // Delay for a random amount of time
        sleep(rand() % 10);

        // Set red light
        trafficLights[2] = RED;
        printf("Red light\n");

        // Delay for a random amount of time
        sleep(rand() % 10);

        // Switch traffic lights
        int i;
        for (i = 0; i < 3; i++) {
            trafficLights[i] = (trafficLights[i] + 1) % 3;
        }
    }

    return 0;
}