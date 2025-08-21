//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_PEDESTRIAN_LIGHT 5
#define GREEN_PEDESTRIAN_LIGHT 6
#define LIGHT_CYCLE_TIME 10
#define PEDESTRIAN_CYCLE_TIME 30

int main() {
    int light = RED_LIGHT;
    int pedestrian_light = RED_PEDESTRIAN_LIGHT;
    int cycle_count = 0;
    int pedestrian_cycle_count = 0;
    time_t start_time = time(NULL);

    while (1) {
        printf("Light: %d\n", light);
        printf("Pedestrian Light: %d\n", pedestrian_light);
        fflush(stdout);

        if (cycle_count == LIGHT_CYCLE_TIME) {
            cycle_count = 0;
            light++;

            if (light == GREEN_LIGHT) {
                pedestrian_light = RED_PEDESTRIAN_LIGHT;
                pedestrian_cycle_count = 0;
            } else if (light == RED_LIGHT) {
                pedestrian_light = GREEN_PEDESTRIAN_LIGHT;
            }
        }

        if (pedestrian_cycle_count == PEDESTRIAN_CYCLE_TIME) {
            pedestrian_cycle_count = 0;
            pedestrian_light++;

            if (pedestrian_light == RED_PEDESTRIAN_LIGHT) {
                light = RED_LIGHT;
            } else if (pedestrian_light == GREEN_PEDESTRIAN_LIGHT) {
                light = GREEN_LIGHT;
            }
        }

        cycle_count++;
        pedestrian_cycle_count++;
        usleep(100000);
    }

    return 0;
}