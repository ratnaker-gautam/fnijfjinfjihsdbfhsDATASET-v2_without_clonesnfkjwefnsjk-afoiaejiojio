//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int cycle_time = 60; // seconds
    int pedestrian_cycle_time = 15; // seconds

    printf("Traffic light controller starting...\n");

    while (1) {
        switch (state) {
            case RED:
                printf("Red light on...\n");
                sleep(cycle_time);
                state = GREEN;
                break;
            case GREEN:
                printf("Green light on...\n");
                sleep(cycle_time);
                state = YELLOW;
                break;
            case YELLOW:
                printf("Yellow light on...\n");
                sleep(5);
                state = RED;
                break;
            default:
                printf("Invalid state: %d\n", state);
                exit(1);
        }

        switch (pedestrian_state) {
            case PEDESTRIAN_RED:
                printf("Pedestrian red light on...\n");
                sleep(pedestrian_cycle_time);
                pedestrian_state = PEDESTRIAN_GREEN;
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green light on...\n");
                sleep(pedestrian_cycle_time);
                pedestrian_state = PEDESTRIAN_RED;
                break;
            default:
                printf("Invalid pedestrian state: %d\n", pedestrian_state);
                exit(1);
        }
    }

    return 0;
}