//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                if (pedestrian_light == PEDESTRIAN_LIGHT) {
                    printf("Pedestrian light is red.\n");
                } else {
                    printf("Pedestrian light is green.\n");
                }
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                if (pedestrian_light == PEDESTRIAN_LIGHT) {
                    printf("Pedestrian light is red.\n");
                } else {
                    printf("Pedestrian light is green.\n");
                }
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                if (pedestrian_light == PEDESTRIAN_LIGHT) {
                    printf("Pedestrian light is red.\n");
                } else {
                    printf("Pedestrian light is green.\n");
                }
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on.\n");
                if (current_light == RED_LIGHT) {
                    printf("Red light is red.\n");
                } else {
                    printf("Red light is green.\n");
                }
                break;
            default:
                break;
        }

        if (current_light == RED_LIGHT) {
            printf("Light changing to yellow...\n");
            current_light = YELLOW_LIGHT;
            pedestrian_light = PEDESTRIAN_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            printf("Light changing to green...\n");
            current_light = GREEN_LIGHT;
            pedestrian_light = PEDESTRIAN_LIGHT;
        } else if (current_light == GREEN_LIGHT) {
            printf("Light changing to red...\n");
            current_light = RED_LIGHT;
            pedestrian_light = PEDESTRIAN_LIGHT;
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("Light changing to red...\n");
            current_light = RED_LIGHT;
            pedestrian_light = PEDESTRIAN_LIGHT;
        }

        sleep(LIGHT_CHANGE_INTERVAL);
    }

    return 0;
}