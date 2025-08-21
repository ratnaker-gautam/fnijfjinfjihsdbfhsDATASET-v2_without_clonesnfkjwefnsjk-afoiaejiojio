//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_INTERVAL 5
#define PEDESTRIAN_INTERVAL 30

void traffic_light_controller(int* current_light, int* pedestrian_light, int light_interval, int pedestrian_interval) {
    int next_light = *current_light;
    int pedestrian_countdown = *pedestrian_light;

    while (1) {
        printf("Current traffic light: %d\n", next_light);
        printf("Pedestrian countdown: %d\n", pedestrian_countdown);

        if (next_light == RED_LIGHT) {
            printf("All vehicles must stop.\n");
        } else if (next_light == YELLOW_LIGHT) {
            printf("Vehicles must slow down and prepare to stop.\n");
        } else if (next_light == GREEN_LIGHT) {
            printf("Vehicles may proceed.\n");
        } else if (next_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrians may cross.\n");
        }

        if (pedestrian_countdown > 0) {
            printf("Pedestrian countdown: %d\n", pedestrian_countdown);
            pedestrian_countdown--;
        } else {
            pedestrian_countdown = pedestrian_interval;
        }

        if (next_light == RED_LIGHT) {
            if (pedestrian_countdown == 0) {
                next_light = GREEN_LIGHT;
            }
        } else if (next_light == GREEN_LIGHT) {
            if (pedestrian_countdown == 0) {
                next_light = YELLOW_LIGHT;
            } else if (pedestrian_countdown == pedestrian_interval - LIGHT_INTERVAL) {
                next_light = YELLOW_LIGHT;
            }
        } else if (next_light == YELLOW_LIGHT) {
            if (pedestrian_countdown == 0) {
                next_light = RED_LIGHT;
            }
        } else if (next_light == PEDESTRIAN_LIGHT) {
            next_light = RED_LIGHT;
        }

        sleep(light_interval);
    }
}

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;

    traffic_light_controller(&current_light, &pedestrian_light, LIGHT_INTERVAL, PEDESTRIAN_INTERVAL);

    return 0;
}