//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15
#define PEDESTRIAN_TIME 20
#define TOTAL_CYCLE_TIME (RED_TIME + YELLOW_TIME + GREEN_TIME + PEDESTRIAN_TIME)
#define NUM_LANES 4

int main() {
    int current_time = 0;
    int current_state = RED;
    int lane_states[NUM_LANES] = {RED, RED, RED, RED};
    int pedestrian_state = RED;

    srand(time(NULL));

    while (1) {
        current_time++;

        if (current_time % TOTAL_CYCLE_TIME == 0) {
            current_state = (current_state + 1) % 4;
            for (int i = 0; i < NUM_LANES; i++) {
                lane_states[i] = current_state;
            }
            pedestrian_state = (pedestrian_state + 1) % 4;
        }

        switch (current_state) {
            case RED:
                printf("All lanes are red, pedestrians can cross.\n");
                break;
            case YELLOW:
                printf("All lanes are yellow, prepare to stop or go.\n");
                break;
            case GREEN:
                printf("All lanes are green, go if safe to do so.\n");
                break;
            case PEDESTRIAN:
                printf("All lanes are red, pedestrians can cross.\n");
                break;
        }

        switch (pedestrian_state) {
            case RED:
                printf("Pedestrians must wait.\n");
                break;
            case YELLOW:
                printf("Pedestrians must wait.\n");
                break;
            case GREEN:
                printf("Pedestrians can cross.\n");
                break;
            case PEDESTRIAN:
                printf("Pedestrians must wait.\n");
                break;
        }

        for (int i = 0; i < NUM_LANES; i++) {
            printf("Lane %d: ", i + 1);
            if (lane_states[i] == RED) {
                printf("red\n");
            } else if (lane_states[i] == YELLOW) {
                printf("yellow\n");
            } else if (lane_states[i] == GREEN) {
                printf("green\n");
            } else {
                printf("pedestrian\n");
            }
        }

        sleep(1);
    }

    return 0;
}