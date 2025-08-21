//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3

int main() {
    int state = RED;
    int pedestrian_state = 0;
    int time_to_change = 5; // seconds
    int time_left = time_to_change;

    while (1) {
        if (state == RED) {
            printf("Traffic light is red.\n");
        } else if (state == YELLOW) {
            printf("Traffic light is yellow.\n");
        } else if (state == GREEN) {
            printf("Traffic light is green.\n");
        } else if (state == PEDESTRIAN) {
            printf("Pedestrian crossing is active.\n");
        }

        if (time_left <= 0) {
            if (state == RED) {
                state = GREEN;
            } else if (state == GREEN) {
                state = YELLOW;
            } else if (state == YELLOW) {
                state = RED;
            } else if (state == PEDESTRIAN) {
                state = RED;
            }

            time_left = time_to_change;
        } else {
            time_left--;
        }

        if (state == PEDESTRIAN && pedestrian_state == 0) {
            printf("Pedestrian crossing is active.\n");
            pedestrian_state = 1;
        } else if (state!= PEDESTRIAN && pedestrian_state == 1) {
            printf("Pedestrian crossing is inactive.\n");
            pedestrian_state = 0;
        }

        if (state == RED && pedestrian_state == 0) {
            printf("Traffic light is red.\n");
        } else if (state == GREEN && pedestrian_state == 1) {
            printf("Traffic light is green.\n");
        } else if (state == YELLOW && pedestrian_state == 0) {
            printf("Traffic light is yellow.\n");
        }

        if (state == RED && pedestrian_state == 1) {
            printf("Pedestrian crossing is active.\n");
        } else if (state == GREEN && pedestrian_state == 0) {
            printf("Pedestrian crossing is inactive.\n");
        } else if (state == YELLOW && pedestrian_state == 1) {
            printf("Pedestrian crossing is active.\n");
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}