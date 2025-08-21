//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// define the duration of each traffic light state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 15

// define the number of lanes
#define LANES 4

void traffic_light_controller(int lane) {
    int state = RED;
    int duration = RED_DURATION;
    int counter = 0;

    while (1) {
        printf("Lane %d: ", lane);
        switch (state) {
            case RED:
                printf("RED (%d seconds)\n", duration);
                break;
            case YELLOW:
                printf("YELLOW (%d seconds)\n", duration);
                break;
            case GREEN:
                printf("GREEN (%d seconds)\n", duration);
                break;
        }

        counter++;
        if (counter == duration) {
            state++;
            counter = 0;
        }

        if (state == GREEN) {
            state = RED;
            duration = RED_DURATION;
        }

        if (state == YELLOW) {
            state = GREEN;
            duration = GREEN_DURATION;
        }

        if (state == RED) {
            state = YELLOW;
            duration = YELLOW_DURATION;
        }

        sleep(1);
    }
}

int main() {
    int i;

    for (i = 1; i <= LANES; i++) {
        printf("Starting traffic light controller for lane %d...\n", i);
        fflush(stdout);
        if (fork() == 0) {
            traffic_light_controller(i);
            exit(0);
        }
    }

    while (1) {
        sleep(1);
    }

    return 0;
}