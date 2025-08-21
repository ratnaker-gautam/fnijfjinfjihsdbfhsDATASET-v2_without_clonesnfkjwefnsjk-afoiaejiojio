//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_DURATION 5

void change_light(int* current_light, int next_light) {
    *current_light = next_light;
}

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
        } else {
            printf("unknown\n");
        }

        printf("Pedestrian light: ");
        if (pedestrian_light == RED_LIGHT) {
            printf("red\n");
        } else if (pedestrian_light == YELLOW_LIGHT) {
            printf("yellow\n");
        } else if (pedestrian_light == GREEN_LIGHT) {
            printf("green\n");
        } else {
            printf("unknown\n");
        }

        if (current_light == RED_LIGHT) {
            change_light(&current_light, YELLOW_LIGHT);
        } else if (current_light == YELLOW_LIGHT) {
            change_light(&current_light, GREEN_LIGHT);
        } else if (current_light == GREEN_LIGHT) {
            change_light(&current_light, RED_LIGHT);
        }

        if (pedestrian_light == RED_LIGHT) {
            change_light(&pedestrian_light, GREEN_LIGHT);
        } else if (pedestrian_light == GREEN_LIGHT) {
            change_light(&pedestrian_light, RED_LIGHT);
        }

        sleep(LIGHT_DURATION);
    }

    return 0;
}