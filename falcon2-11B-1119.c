//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int red;
    int yellow;
    int green;
} TrafficLightState;

void *traffic_light_controller(void *args) {
    TrafficLightState *state = (TrafficLightState *) args;
    int cycles = 1000;

    while (cycles > 0) {
        // Change the traffic light state
        state->red = 1;
        state->yellow = 1;
        state->green = 1;
        printf("Red light\n");
        fflush(stdout);
        usleep(10000);

        state->red = 0;
        state->yellow = 1;
        state->green = 0;
        printf("Yellow light\n");
        fflush(stdout);
        usleep(10000);

        state->red = 0;
        state->yellow = 0;
        state->green = 1;
        printf("Green light\n");
        fflush(stdout);
        usleep(10000);

        cycles--;
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t thread;
    TrafficLightState state = {1, 1, 1};

    pthread_create(&thread, NULL, traffic_light_controller, &state);

    pthread_join(thread, NULL);

    return 0;
}