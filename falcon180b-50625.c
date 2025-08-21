//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int main() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int timer = 0;
    int cycle_time = 5;

    while (1) {
        if (current_light == RED_LIGHT) {
            printf("Traffic light is red. ");
            if (timer == cycle_time) {
                current_light = YELLOW_LIGHT;
                next_light = GREEN_LIGHT;
                pedestrian_light = RED_LIGHT;
                timer = 0;
            } else {
                timer++;
            }
        } else if (current_light == YELLOW_LIGHT) {
            printf("Traffic light is yellow. ");
            if (timer == cycle_time) {
                current_light = RED_LIGHT;
                next_light = GREEN_LIGHT;
                pedestrian_light = RED_LIGHT;
                timer = 0;
            } else {
                timer++;
            }
        } else if (current_light == GREEN_LIGHT) {
            printf("Traffic light is green. ");
            if (timer == cycle_time) {
                current_light = YELLOW_LIGHT;
                next_light = RED_LIGHT;
                pedestrian_light = GREEN_LIGHT;
                timer = 0;
            } else {
                timer++;
            }
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrian light is red. ");
            if (timer == cycle_time) {
                current_light = GREEN_LIGHT;
                next_light = RED_LIGHT;
                pedestrian_light = RED_LIGHT;
                timer = 0;
            } else {
                timer++;
            }
        } else {
            printf("Invalid light. ");
        }
        current_light = next_light;
        next_light = (next_light + 1) % 4;
        sleep(1);
    }

    return 0;
}