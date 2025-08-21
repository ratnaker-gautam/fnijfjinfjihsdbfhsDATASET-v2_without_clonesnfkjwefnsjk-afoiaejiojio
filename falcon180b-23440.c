//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states for the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 20

// Define the function prototypes
void traffic_light_controller(int state, int duration);
void red_state(int duration);
void yellow_state(int duration);
void green_state(int duration);

int main() {
    srand(time(NULL));
    int state = RED;
    int duration = RED_DURATION;

    // Call the traffic light controller function
    traffic_light_controller(state, duration);

    return 0;
}

// Traffic light controller function
void traffic_light_controller(int state, int duration) {
    switch (state) {
        case RED:
            red_state(duration);
            break;
        case YELLOW:
            yellow_state(duration);
            break;
        case GREEN:
            green_state(duration);
            break;
        default:
            printf("Invalid state\n");
            break;
    }
}

// Red state function
void red_state(int duration) {
    printf("Traffic light is red for %d seconds\n", duration);
    sleep(duration);

    // Call the traffic light controller function again to change the state
    traffic_light_controller(YELLOW, YELLOW_DURATION);
}

// Yellow state function
void yellow_state(int duration) {
    printf("Traffic light is yellow for %d seconds\n", duration);
    sleep(duration);

    // Call the traffic light controller function again to change the state
    traffic_light_controller(GREEN, GREEN_DURATION);
}

// Green state function
void green_state(int duration) {
    printf("Traffic light is green for %d seconds\n", duration);
    sleep(duration);

    // Call the traffic light controller function again to change the state
    traffic_light_controller(RED, RED_DURATION);
}