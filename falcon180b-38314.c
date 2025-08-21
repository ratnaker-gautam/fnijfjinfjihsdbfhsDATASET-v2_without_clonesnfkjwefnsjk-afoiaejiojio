//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

#define NSEC_PER_SEC 1000000000L
#define SEC_PER_MIN 60L

void sleep_ns(long long ns) {
    struct timespec ts = {0};
    ts.tv_sec = ns / NSEC_PER_SEC;
    ts.tv_nsec = ns % NSEC_PER_SEC;
    nanosleep(&ts, NULL);
}

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int cycle_time = 60; // in seconds
    int pedestrian_cycle_time = 10; // in seconds

    while (1) {
        switch (state) {
            case RED:
                printf("Traffic light is red\n");
                sleep_ns(cycle_time * NSEC_PER_SEC);
                state = GREEN;
                break;

            case GREEN:
                printf("Traffic light is green\n");
                sleep_ns(cycle_time * NSEC_PER_SEC);
                state = YELLOW;
                break;

            case YELLOW:
                printf("Traffic light is yellow\n");
                sleep_ns(cycle_time * NSEC_PER_SEC);
                state = RED;
                break;

            default:
                break;
        }

        switch (pedestrian_state) {
            case PEDESTRIAN_RED:
                printf("Pedestrian light is red\n");
                sleep_ns(pedestrian_cycle_time * NSEC_PER_SEC);
                pedestrian_state = PEDESTRIAN_GREEN;
                break;

            case PEDESTRIAN_GREEN:
                printf("Pedestrian light is green\n");
                sleep_ns(pedestrian_cycle_time * NSEC_PER_SEC);
                pedestrian_state = PEDESTRIAN_RED;
                break;

            default:
                break;
        }
    }

    return 0;
}