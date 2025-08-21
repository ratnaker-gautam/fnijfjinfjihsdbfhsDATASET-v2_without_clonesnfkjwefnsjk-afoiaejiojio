//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

#define NUM_LANES 4
#define PEDESTRIAN_CROSSING_TIME 10 // in seconds
#define MIN_GREEN_TIME 10 // in seconds
#define MAX_GREEN_TIME 30 // in seconds
#define YELLOW_TIME 3 // in seconds

int main() {
    int num_lanes = NUM_LANES;
    int lane_states[NUM_LANES] = {RED, RED, RED, RED};
    int pedestrian_state = RED;
    int green_time = rand() % (MAX_GREEN_TIME - MIN_GREEN_TIME + 1) + MIN_GREEN_TIME;
    int yellow_time = YELLOW_TIME;
    int pedestrian_green_time = PEDESTRIAN_CROSSING_TIME;
    int total_time = green_time + yellow_time + pedestrian_green_time;

    srand(time(NULL));

    while (1) {
        system("clear");
        printf("Traffic Light Controller\n");

        for (int i = 0; i < num_lanes; i++) {
            if (lane_states[i] == RED) {
                printf("Lane %d: Red\n", i + 1);
            } else if (lane_states[i] == YELLOW) {
                printf("Lane %d: Yellow\n", i + 1);
            } else if (lane_states[i] == GREEN) {
                printf("Lane %d: Green\n", i + 1);
            } else if (lane_states[i] == PEDESTRIAN_GREEN) {
                printf("Lane %d: Pedestrian Green\n", i + 1);
            }
        }

        if (pedestrian_state == RED) {
            printf("Pedestrian Crossing: Red\n");
        } else if (pedestrian_state == YELLOW) {
            printf("Pedestrian Crossing: Yellow\n");
        } else if (pedestrian_state == GREEN) {
            printf("Pedestrian Crossing: Green\n");
        }

        printf("Total Time: %d seconds\n", total_time);

        for (int i = 0; i < num_lanes; i++) {
            lane_states[i] = (lane_states[i] + 1) % 4;
        }

        pedestrian_state = (pedestrian_state + 1) % 3;

        sleep(total_time);
    }

    return 0;
}