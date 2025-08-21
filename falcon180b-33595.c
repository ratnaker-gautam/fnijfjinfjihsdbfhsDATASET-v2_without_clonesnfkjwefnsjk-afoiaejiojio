//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each traffic light state (in seconds)
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 15

// Define the total duration of the traffic light cycle (in seconds)
#define CYCLE_DURATION (RED_DURATION + YELLOW_DURATION + GREEN_DURATION)

void traffic_light_controller(int duration) {
    // Initialize the traffic light state to red
    int state = RED;

    // Loop until the specified duration has elapsed
    while (duration > 0) {
        // Print the current traffic light state
        printf("Current state: %s\n", state == RED? "Red" : state == YELLOW? "Yellow" : "Green");

        // Update the traffic light state
        switch (state) {
            case RED:
                state = YELLOW;
                break;
            case YELLOW:
                state = GREEN;
                break;
            case GREEN:
                state = RED;
                break;
        }

        // Wait for the appropriate duration before updating the state again
        switch (state) {
            case RED:
                duration -= RED_DURATION;
                break;
            case YELLOW:
                duration -= YELLOW_DURATION;
                break;
            case GREEN:
                duration -= GREEN_DURATION;
                break;
        }

        // Sleep for a short period to simulate the passage of time
        usleep(100000); // 100ms
    }
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Simulate the traffic light controller for a random duration between 60 and 120 seconds
    int duration = rand() % 61 + 60;

    // Run the traffic light controller for the specified duration
    traffic_light_controller(duration);

    return 0;
}