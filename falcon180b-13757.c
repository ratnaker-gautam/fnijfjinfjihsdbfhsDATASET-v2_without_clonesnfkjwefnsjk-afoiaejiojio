//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_INTERVAL 5

int main() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;
    int pedestrian_light = RED_LIGHT;

    while (1) {
        if (current_light == RED_LIGHT && next_light == GREEN_LIGHT) {
            printf("Changing from red to green...\n");
            current_light = YELLOW_LIGHT;
            next_light = RED_LIGHT;
            pedestrian_light = RED_LIGHT;
        } else if (current_light == GREEN_LIGHT && next_light == RED_LIGHT) {
            printf("Changing from green to red...\n");
            current_light = YELLOW_LIGHT;
            next_light = GREEN_LIGHT;
            pedestrian_light = GREEN_LIGHT;
        } else if (current_light == YELLOW_LIGHT && next_light == RED_LIGHT) {
            printf("Changing from yellow to red...\n");
            current_light = RED_LIGHT;
            next_light = GREEN_LIGHT;
            pedestrian_light = RED_LIGHT;
        } else if (current_light == YELLOW_LIGHT && next_light == GREEN_LIGHT) {
            printf("Changing from yellow to green...\n");
            current_light = GREEN_LIGHT;
            next_light = YELLOW_LIGHT;
            pedestrian_light = RED_LIGHT;
        } else if (current_light == PEDESTRIAN_LIGHT && next_light == RED_LIGHT) {
            printf("Changing from pedestrian to red...\n");
            current_light = YELLOW_LIGHT;
            next_light = GREEN_LIGHT;
            pedestrian_light = RED_LIGHT;
        } else if (current_light == PEDESTRIAN_LIGHT && next_light == GREEN_LIGHT) {
            printf("Changing from pedestrian to green...\n");
            current_light = GREEN_LIGHT;
            next_light = YELLOW_LIGHT;
            pedestrian_light = RED_LIGHT;
        }

        sleep(LIGHT_INTERVAL);
    }

    return 0;
}