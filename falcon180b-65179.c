//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define GREEN 2
#define YELLOW 3
#define PED_GREEN 4
#define PED_RED 5

#define NSEC_IN_SEC 1000000000L

int main() {
    int state = RED;
    int ped_state = PED_RED;
    int count = 0;
    int cycle_time = 60; // in seconds
    int green_time = 30; // in seconds
    int yellow_time = 5; // in seconds
    int ped_green_time = 20; // in seconds
    int ped_red_time = 40; // in seconds
    int start_time = 0;
    int end_time = 0;

    srand(time(NULL));

    while (1) {
        if (state == RED) {
            start_time = time(NULL);
            printf("Traffic light is red\n");
            fflush(stdout);
        } else if (state == GREEN) {
            end_time = time(NULL);
            printf("Traffic light is green\n");
            fflush(stdout);
        } else if (state == YELLOW) {
            printf("Traffic light is yellow\n");
            fflush(stdout);
        } else if (state == PED_GREEN) {
            printf("Pedestrian light is green\n");
            fflush(stdout);
        } else if (state == PED_RED) {
            printf("Pedestrian light is red\n");
            fflush(stdout);
        }

        if (count == cycle_time) {
            if (state == RED) {
                state = GREEN;
            } else if (state == GREEN) {
                state = YELLOW;
            } else if (state == YELLOW) {
                state = RED;
            }
            count = 0;
        } else if (count == green_time && state == GREEN) {
            state = YELLOW;
        } else if (count == yellow_time && state == YELLOW) {
            state = RED;
        } else if (count == ped_green_time && state == PED_GREEN) {
            state = PED_RED;
        } else if (count == ped_red_time && state == PED_RED) {
            state = PED_GREEN;
        }

        count++;
        sleep(1);
    }

    return 0;
}