//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

int main() {
    int lane_status[NUM_LANES] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
    int pedestrian_status = RED_LIGHT;
    int lane_count = 0;
    int pedestrian_count = 0;
    int change_time = 5; // seconds

    srand(time(NULL));

    while (1) {
        if (lane_status[lane_count] == GREEN_LIGHT) {
            lane_status[lane_count] = YELLOW_LIGHT;
            pedestrian_status = RED_LIGHT;
            printf("Lane %d turns yellow.\n", lane_count + 1);
            printf("Pedestrians must stop.\n");
        } else if (lane_status[lane_count] == YELLOW_LIGHT) {
            if (pedestrian_status == RED_LIGHT) {
                lane_status[lane_count] = GREEN_LIGHT;
                printf("Lane %d turns green.\n", lane_count + 1);
            } else {
                lane_status[lane_count] = RED_LIGHT;
                printf("Lane %d turns red.\n", lane_count + 1);
                printf("Pedestrians may cross.\n");
            }
        } else if (lane_status[lane_count] == RED_LIGHT) {
            if (pedestrian_status == RED_LIGHT) {
                printf("All lanes are red. Pedestrians may cross.\n");
            } else {
                printf("Lane %d is red. Pedestrians must stop.\n", lane_count + 1);
            }
        }

        if (pedestrian_status == GREEN_LIGHT) {
            pedestrian_status = YELLOW_LIGHT;
            printf("Pedestrians must hurry.\n");
        } else if (pedestrian_status == YELLOW_LIGHT) {
            pedestrian_status = RED_LIGHT;
            printf("Pedestrians must stop.\n");
        } else if (pedestrian_status == RED_LIGHT) {
            pedestrian_status = GREEN_LIGHT;
            printf("Pedestrians may cross.\n");
        }

        lane_count = (lane_count + 1) % NUM_LANES;
        pedestrian_count = (pedestrian_count + 1) % (change_time * 2);
        if (pedestrian_count == 0) {
            pedestrian_status = (pedestrian_status + 1) % PEDESTRIAN_LIGHT;
        }

        sleep(1);
    }

    return 0;
}