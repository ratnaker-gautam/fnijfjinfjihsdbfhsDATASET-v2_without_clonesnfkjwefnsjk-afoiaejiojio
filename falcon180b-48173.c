//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum traffic_light_state {
    RED,
    YELLOW,
    GREEN
};

// Function to print the current state of the traffic light
void print_traffic_light_state(enum traffic_light_state state) {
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
    }
}

// Function to change the state of the traffic light
void change_traffic_light_state(enum traffic_light_state* state) {
    switch (*state) {
        case RED:
            *state = YELLOW;
            break;
        case YELLOW:
            *state = GREEN;
            break;
        case GREEN:
            *state = RED;
            break;
    }
}

// Function to simulate the passage of time
void sleep_for_seconds(int seconds) {
    struct timespec ts;
    ts.tv_sec = seconds;
    ts.tv_nsec = 0;
    nanosleep(&ts, NULL);
}

int main() {
    enum traffic_light_state state = RED;

    while (1) {
        print_traffic_light_state(state);
        sleep_for_seconds(1);
        change_traffic_light_state(&state);
    }

    return 0;
}