//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: automated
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

void light_cycle(int *current_light) {
    switch (*current_light) {
        case RED_LIGHT:
            *current_light = GREEN_LIGHT;
            printf("Light changed to green.\n");
            break;
        case YELLOW_LIGHT:
            *current_light = RED_LIGHT;
            printf("Light changed to red.\n");
            break;
        case GREEN_LIGHT:
            *current_light = YELLOW_LIGHT;
            printf("Light changed to yellow.\n");
            break;
        default:
            printf("Invalid light state.\n");
            break;
    }
}

void pedestrian_cycle(int *current_pedestrian_light) {
    switch (*current_pedestrian_light) {
        case RED_PEDESTRIAN_LIGHT:
            *current_pedestrian_light = GREEN_PEDESTRIAN_LIGHT;
            printf("Pedestrian light changed to green.\n");
            break;
        case GREEN_PEDESTRIAN_LIGHT:
            *current_pedestrian_light = RED_PEDESTRIAN_LIGHT;
            printf("Pedestrian light changed to red.\n");
            break;
        default:
            printf("Invalid pedestrian light state.\n");
            break;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int current_pedestrian_light = RED_PEDESTRIAN_LIGHT;

    while (1) {
        light_cycle(&current_light);
        sleep(LIGHT_CYCLE_TIME);

        pedestrian_cycle(&current_pedestrian_light);
        sleep(PEDESTRIAN_CYCLE_TIME);
    }

    return 0;
}