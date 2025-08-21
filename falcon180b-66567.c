//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_CHANGE_INTERVAL 5 // seconds

void traffic_light_controller(int light_state, int* current_light, int* pedestrian_light, int* light_change_time) {
    if (light_state == RED_LIGHT) {
        *current_light = RED_LIGHT;
        *pedestrian_light = PEDESTRIAN_LIGHT;
        printf("Traffic light is red\n");
        printf("Pedestrian light is red\n");
    } else if (light_state == YELLOW_LIGHT) {
        *current_light = YELLOW_LIGHT;
        *pedestrian_light = PEDESTRIAN_LIGHT;
        printf("Traffic light is yellow\n");
        printf("Pedestrian light is red\n");
    } else if (light_state == GREEN_LIGHT) {
        *current_light = GREEN_LIGHT;
        *pedestrian_light = PEDESTRIAN_LIGHT;
        printf("Traffic light is green\n");
        printf("Pedestrian light is red\n");
    } else if (light_state == PEDESTRIAN_LIGHT) {
        *current_light = RED_LIGHT;
        *pedestrian_light = PEDESTRIAN_LIGHT;
        printf("Traffic light is red\n");
        printf("Pedestrian light is green\n");
    }

    if (*light_change_time == 0) {
        *light_change_time = LIGHT_CHANGE_INTERVAL;
        if (*current_light == RED_LIGHT) {
            *current_light = GREEN_LIGHT;
        } else if (*current_light == GREEN_LIGHT) {
            *current_light = YELLOW_LIGHT;
        } else if (*current_light == YELLOW_LIGHT) {
            *current_light = RED_LIGHT;
        }
    } else {
        (*light_change_time)--;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int light_change_time = 0;

    srand(time(NULL));

    while (1) {
        traffic_light_controller(current_light, &current_light, &pedestrian_light, &light_change_time);
        printf("\n");
        sleep(1);
    }

    return 0;
}