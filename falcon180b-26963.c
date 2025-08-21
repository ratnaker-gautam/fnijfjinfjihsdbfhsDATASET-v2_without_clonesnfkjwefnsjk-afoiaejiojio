//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20
#define PEDESTRIAN_LIGHT_DURATION 10
#define TOTAL_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION + PEDESTRIAN_LIGHT_DURATION)

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int duration = TOTAL_DURATION;
    int i;

    printf("Traffic light controller started.\n");

    while (1) {
        for (i = 0; i < duration; i++) {
            if (current_light == RED_LIGHT) {
                printf("Red light is on.\n");
            } else if (current_light == YELLOW_LIGHT) {
                printf("Yellow light is on.\n");
            } else if (current_light == GREEN_LIGHT) {
                printf("Green light is on.\n");
            } else if (current_light == PEDESTRIAN_LIGHT) {
                printf("Pedestrian light is on.\n");
            }

            if (current_light == RED_LIGHT) {
                if (i == RED_LIGHT_DURATION - 1) {
                    current_light = YELLOW_LIGHT;
                }
            } else if (current_light == YELLOW_LIGHT) {
                if (i == YELLOW_LIGHT_DURATION - 1) {
                    current_light = GREEN_LIGHT;
                }
            } else if (current_light == GREEN_LIGHT) {
                if (i == GREEN_LIGHT_DURATION - 1) {
                    current_light = YELLOW_LIGHT;
                }
            } else if (current_light == PEDESTRIAN_LIGHT) {
                if (i == PEDESTRIAN_LIGHT_DURATION - 1) {
                    current_light = RED_LIGHT;
                }
            }
        }

        duration = TOTAL_DURATION;
    }

    return 0;
}