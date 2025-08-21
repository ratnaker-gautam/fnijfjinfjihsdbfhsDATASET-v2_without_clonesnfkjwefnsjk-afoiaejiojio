//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define PEDESTRIAN_RED 5
#define PEDESTRIAN_GREEN 6

#define LIGHT_CHANGE_DELAY 5

int main() {
    int current_light = RED;
    int pedestrian_light = PEDESTRIAN_RED;

    while (1) {
        switch (current_light) {
            case RED:
                printf("The traffic light is red.\n");
                break;
            case YELLOW:
                printf("The traffic light is yellow.\n");
                break;
            case GREEN:
                printf("The traffic light is green.\n");
                break;
            default:
                printf("Invalid traffic light state.\n");
        }

        switch (pedestrian_light) {
            case PEDESTRIAN_RED:
                printf("The pedestrian light is red.\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("The pedestrian light is green.\n");
                break;
            default:
                printf("Invalid pedestrian light state.\n");
        }

        if (current_light == RED) {
            printf("The pedestrian light is green.\n");
        } else if (current_light == GREEN) {
            printf("The pedestrian light is red.\n");
        }

        if (pedestrian_light == PEDESTRIAN_GREEN) {
            printf("The traffic light is red.\n");
        } else if (pedestrian_light == PEDESTRIAN_RED) {
            printf("The traffic light is green.\n");
        }

        if (current_light == RED && pedestrian_light == PEDESTRIAN_RED) {
            printf("All lights are red.\n");
        } else if (current_light == GREEN && pedestrian_light == PEDESTRIAN_GREEN) {
            printf("All lights are green.\n");
        }

        if (current_light == RED) {
            current_light = GREEN;
        } else if (current_light == GREEN) {
            current_light = YELLOW;
        } else if (current_light == YELLOW) {
            current_light = RED;
        }

        if (pedestrian_light == PEDESTRIAN_RED) {
            pedestrian_light = PEDESTRIAN_GREEN;
        } else if (pedestrian_light == PEDESTRIAN_GREEN) {
            pedestrian_light = PEDESTRIAN_RED;
        }

        sleep(LIGHT_CHANGE_DELAY);
    }

    return 0;
}