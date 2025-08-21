//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the duration of each traffic light phase in seconds
#define RED_LIGHT_DURATION 15
#define GREEN_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5

int main() {
    // Initialize the traffic light state to red
    int traffic_light_state = 0;

    // Initialize the time for each phase
    int red_light_time = RED_LIGHT_DURATION;
    int green_light_time = GREEN_LIGHT_DURATION;
    int yellow_light_time = YELLOW_LIGHT_DURATION;

    // Seed the random number generator with the current time
    srand(time(NULL));

    while (1) {
        printf("Current traffic light state: %d\n", traffic_light_state);

        // Transition to the next state
        if (traffic_light_state == 0) {
            traffic_light_state = 1;
        } else if (traffic_light_state == 1) {
            traffic_light_state = 2;
        } else if (traffic_light_state == 2) {
            traffic_light_state = 0;
        }

        // Update the time for each phase
        if (traffic_light_state == 0) {
            red_light_time--;
        } else if (traffic_light_state == 1) {
            green_light_time--;
        } else if (traffic_light_state == 2) {
            yellow_light_time--;
        }

        // Transition to the next state when the time for the current phase is over
        if (red_light_time <= 0) {
            traffic_light_state = 1;
            red_light_time = RED_LIGHT_DURATION;
        } else if (green_light_time <= 0) {
            traffic_light_state = 2;
            green_light_time = GREEN_LIGHT_DURATION;
        } else if (yellow_light_time <= 0) {
            traffic_light_state = 0;
            yellow_light_time = YELLOW_LIGHT_DURATION;
        }

        // Randomly change the duration of the next phase
        red_light_time = RED_LIGHT_DURATION + rand() % 10;
        green_light_time = GREEN_LIGHT_DURATION + rand() % 10;
        yellow_light_time = YELLOW_LIGHT_DURATION + rand() % 10;

        // Sleep for a random amount of time between 0 and 1 second
        usleep(rand() % 1000000);
    }

    return 0;
}