//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

#define LIGHT_CYCLE_TIME 10 // seconds
#define PEDESTRIAN_CYCLE_TIME 20 // seconds
#define TOTAL_LIGHTS 5

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_RED;
    int light_index = 0;
    time_t start_time = time(NULL);

    while (1) {
        if (current_light == RED_LIGHT) {
            printf("Light %d is red\n", light_index);
        } else if (current_light == YELLOW_LIGHT) {
            printf("Light %d is yellow\n", light_index);
        } else if (current_light == GREEN_LIGHT) {
            printf("Light %d is green\n", light_index);
        } else if (current_light == PEDESTRIAN_GREEN) {
            printf("Pedestrian light is green\n");
        } else if (current_light == PEDESTRIAN_RED) {
            printf("Pedestrian light is red\n");
        }

        if (difftime(time(NULL), start_time) >= LIGHT_CYCLE_TIME) {
            current_light++;
            if (current_light > GREEN_LIGHT) {
                current_light = RED_LIGHT;
            }
            light_index++;
            if (light_index >= TOTAL_LIGHTS) {
                light_index = 0;
            }
            start_time = time(NULL);
        }

        if (difftime(time(NULL), start_time) >= PEDESTRIAN_CYCLE_TIME) {
            pedestrian_light++;
            if (pedestrian_light > PEDESTRIAN_RED) {
                pedestrian_light = PEDESTRIAN_GREEN;
            }
        }
    }

    return 0;
}