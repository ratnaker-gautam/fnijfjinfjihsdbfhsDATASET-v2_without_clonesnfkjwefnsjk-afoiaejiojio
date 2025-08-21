//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

// Function to print the current state of the traffic light
void print_state(int state) {
    switch (state) {
        case RED:
            printf("Traffic light is RED\n");
            break;
        case YELLOW:
            printf("Traffic light is YELLOW\n");
            break;
        case GREEN:
            printf("Traffic light is GREEN\n");
            break;
    }
}

// Function to change the state of the traffic light
void change_state(int* state) {
    int next_state;

    if (*state == RED) {
        next_state = GREEN;
    } else if (*state == YELLOW) {
        next_state = RED;
    } else {
        next_state = YELLOW;
    }

    *state = next_state;
}

// Function to simulate the traffic light controller
void traffic_light_controller(int duration_red, int duration_yellow, int duration_green) {
    int state = RED;
    int i;

    for (i = 0; i < 10; i++) {
        print_state(state);
        change_state(&state);
        sleep(duration_red + duration_yellow + duration_green);
    }
}

int main() {
    int duration_red = 5;
    int duration_yellow = 3;
    int duration_green = 7;

    traffic_light_controller(duration_red, duration_yellow, duration_green);

    return 0;
}