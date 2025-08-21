//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int switch_time = 5; // seconds
    int pedestrian_switch_time = 10; // seconds
    time_t start_time = time(NULL);

    while (1) {
        time_t current_time = time(NULL);
        int elapsed_seconds = difftime(current_time, start_time);

        if (elapsed_seconds >= switch_time) {
            if (state == RED) {
                state = GREEN;
                pedestrian_state = PEDESTRIAN_RED;
            } else if (state == GREEN) {
                state = YELLOW;
                pedestrian_state = PEDESTRIAN_GREEN;
            } else if (state == YELLOW) {
                state = RED;
                pedestrian_state = PEDESTRIAN_RED;
            }

            start_time = current_time;
        }

        if (elapsed_seconds >= pedestrian_switch_time) {
            if (pedestrian_state == PEDESTRIAN_RED) {
                pedestrian_state = PEDESTRIAN_GREEN;
            } else if (pedestrian_state == PEDESTRIAN_GREEN) {
                pedestrian_state = PEDESTRIAN_RED;
            }

            start_time = current_time;
        }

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
            default:
                printf("Invalid traffic light state\n");
        }

        switch (pedestrian_state) {
            case PEDESTRIAN_RED:
                printf("Pedestrian signal is red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian signal is green\n");
                break;
            default:
                printf("Invalid pedestrian signal state\n");
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}