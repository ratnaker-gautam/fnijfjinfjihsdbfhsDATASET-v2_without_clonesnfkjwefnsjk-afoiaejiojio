//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 30
#define YELLOW_DURATION 3
#define GREEN_DURATION 30

void traffic_light(int state) {
    switch (state) {
        case RED:
            printf("Traffic light is red\n");
            break;
        case YELLOW:
            printf("Traffic light is yellow\n");
            break;
        case GREEN:
            printf("Traffic light is green\n");
            break;
        default:
            printf("Invalid state\n");
            break;
    }
}

int main() {
    int state = RED;
    int duration = RED_DURATION;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Loop indefinitely
    while (1) {
        // Display the current state of the traffic light
        traffic_light(state);

        // Wait for the duration of the current state
        sleep(duration);

        // Randomly change the traffic light state
        state = rand() % 3;

        // Update the duration based on the new state
        duration = (state == RED)? RED_DURATION : (state == YELLOW)? YELLOW_DURATION : GREEN_DURATION;
    }

    return 0;
}