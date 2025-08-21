//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>

// Define the traffic light states
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Define the duration of each traffic light state in seconds
#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20

int main() {
    // Initialize the traffic light state to red
    int traffic_light_state = RED_LIGHT;

    // Loop indefinitely to simulate continuous operation
    while (1) {
        printf("The traffic light is currently %s\n", traffic_light_state == RED_LIGHT? "red" : traffic_light_state == YELLOW_LIGHT? "yellow" : "green");

        // Wait for the appropriate duration based on the current traffic light state
        switch (traffic_light_state) {
            case RED_LIGHT:
                printf("Waiting for %d seconds...\n", RED_LIGHT_DURATION);
                fflush(stdout);
                sleep(RED_LIGHT_DURATION);
                break;
            case YELLOW_LIGHT:
                printf("Waiting for %d seconds...\n", YELLOW_LIGHT_DURATION);
                fflush(stdout);
                sleep(YELLOW_LIGHT_DURATION);
                break;
            case GREEN_LIGHT:
                printf("Waiting for %d seconds...\n", GREEN_LIGHT_DURATION);
                fflush(stdout);
                sleep(GREEN_LIGHT_DURATION);
                break;
        }

        // Transition to the next traffic light state
        switch (traffic_light_state) {
            case RED_LIGHT:
                traffic_light_state = GREEN_LIGHT;
                break;
            case YELLOW_LIGHT:
                traffic_light_state = RED_LIGHT;
                break;
            case GREEN_LIGHT:
                traffic_light_state = YELLOW_LIGHT;
                break;
        }
    }

    return 0;
}