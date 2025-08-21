//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_DELAY 3

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;

    while (1) {
        printf("Current light: ");
        if (current_light == RED_LIGHT) {
            printf("red\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("yellow\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("green\n");
        }

        printf("Pedestrian light: ");
        if (pedestrian_light == RED_LIGHT) {
            printf("red\n");
        } else if (pedestrian_light == YELLOW_LIGHT) {
            printf("yellow\n");
        } else if (pedestrian_light == GREEN_LIGHT) {
            printf("green\n");
        }

        if (current_light == RED_LIGHT) {
            if (pedestrian_light == GREEN_LIGHT) {
                printf("Changing to yellow...\n");
                current_light = YELLOW_LIGHT;
                pedestrian_light = RED_LIGHT;
            }
        } else if (current_light == YELLOW_LIGHT) {
            if (pedestrian_light == RED_LIGHT) {
                printf("Changing to green...\n");
                current_light = GREEN_LIGHT;
                pedestrian_light = GREEN_LIGHT;
            }
        } else if (current_light == GREEN_LIGHT) {
            if (pedestrian_light == RED_LIGHT) {
                printf("Changing to yellow...\n");
                current_light = YELLOW_LIGHT;
                pedestrian_light = YELLOW_LIGHT;
            }
        }

        sleep(LIGHT_CHANGE_DELAY);
    }

    return 0;
}