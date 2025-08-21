//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_TIME 5
#define GREEN_TIME 5
#define YELLOW_TIME 2

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int timer;
} TrafficLight;

TrafficLight light;

void change_light(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->timer = GREEN_TIME;
            printf("Traffic light changed to GREEN for %d seconds.\n", GREEN_TIME);
            break;
        case GREEN:
            light->state = YELLOW;
            light->timer = YELLOW_TIME;
            printf("Traffic light changed to YELLOW for %d seconds.\n", YELLOW_TIME);
            break;
        case YELLOW:
            light->state = RED;
            light->timer = RED_TIME;
            printf("Traffic light changed to RED for %d seconds.\n", RED_TIME);
            break;
    }
}

void timer_handler(int signum) {
    if (light.timer > 0) {
        light.timer--;
        return;
    }

    change_light(&light);
}

int main() {
    // Initialize the traffic light state
    light.state = RED;
    light.timer = RED_TIME;

    // Set up the signal handler for alarms
    signal(SIGALRM, timer_handler);
    ualarm(1000000, 1000000); // Set up a 1 second timer

    printf("Traffic light controller started.\n");
    printf("Initial state: RED for %d seconds.\n", RED_TIME);

    while (true) {
        pause(); // Wait for a signal
    }

    return EXIT_SUCCESS;
}