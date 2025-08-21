//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each traffic light state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 20

// Define the total duration of the traffic light cycle in seconds
#define TOTAL_DURATION (RED_DURATION + YELLOW_DURATION + GREEN_DURATION)

// Define the traffic light state variables
int current_state = RED;
int next_state = GREEN;
bool is_transitioning = false;

// Define the function prototypes
void transition_traffic_light();
void change_state(int new_state);

int main() {
    srand(time(NULL));

    // Initialize the traffic light
    change_state(RED);

    // Run the traffic light cycle forever
    while (true) {
        transition_traffic_light();
        sleep(1);
    }

    return 0;
}

void transition_traffic_light() {
    if (is_transitioning) {
        return;
    }

    is_transitioning = true;

    if (current_state == RED) {
        change_state(YELLOW);
        printf("Transitioning from red to yellow\n");
    }
    else if (current_state == YELLOW) {
        change_state(GREEN);
        printf("Transitioning from yellow to green\n");
    }
    else if (current_state == GREEN) {
        change_state(YELLOW);
        printf("Transitioning from green to yellow\n");
    }

    is_transitioning = false;
}

void change_state(int new_state) {
    if (new_state == RED) {
        printf("Traffic light is now red\n");
    }
    else if (new_state == YELLOW) {
        printf("Traffic light is now yellow\n");
    }
    else if (new_state == GREEN) {
        printf("Traffic light is now green\n");
    }

    current_state = new_state;
}