//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

#define NUM_ROADS 4
#define NUM_PEDESTRIAN_LANES 2

int main() {
    int i, j;
    int road_state[NUM_ROADS];
    int pedestrian_state[NUM_PEDESTRIAN_LANES];
    int current_time = 0;

    for (i = 0; i < NUM_ROADS; i++) {
        road_state[i] = RED;
    }

    for (j = 0; j < NUM_PEDESTRIAN_LANES; j++) {
        pedestrian_state[j] = PEDESTRIAN_RED;
    }

    while (1) {
        current_time++;
        printf("Current Time: %d\n", current_time);

        for (i = 0; i < NUM_ROADS; i++) {
            switch (road_state[i]) {
                case RED:
                    road_state[i] = GREEN;
                    break;
                case YELLOW:
                    road_state[i] = RED;
                    break;
                case GREEN:
                    road_state[i] = YELLOW;
                    break;
            }
        }

        for (j = 0; j < NUM_PEDESTRIAN_LANES; j++) {
            switch (pedestrian_state[j]) {
                case PEDESTRIAN_RED:
                    pedestrian_state[j] = PEDESTRIAN_GREEN;
                    break;
                case PEDESTRIAN_GREEN:
                    pedestrian_state[j] = PEDESTRIAN_RED;
                    break;
            }
        }
    }

    return 0;
}