//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_DURATION 5
#define PEDESTRIAN_DURATION 10

void traffic_light(int* light_state) {
    switch(*light_state) {
        case RED_LIGHT:
            *light_state = GREEN_LIGHT;
            printf("Light turned green\n");
            break;
        case GREEN_LIGHT:
            *light_state = YELLOW_LIGHT;
            printf("Light turned yellow\n");
            break;
        case YELLOW_LIGHT:
            *light_state = RED_LIGHT;
            printf("Light turned red\n");
            break;
        case PEDESTRIAN_LIGHT:
            *light_state = GREEN_LIGHT;
            printf("Pedestrian light turned green\n");
            break;
        default:
            printf("Invalid light state\n");
    }
}

void pedestrian_light(int* light_state) {
    switch(*light_state) {
        case RED_LIGHT:
            *light_state = PEDESTRIAN_LIGHT;
            printf("Pedestrian light turned red\n");
            break;
        case GREEN_LIGHT:
            *light_state = PEDESTRIAN_LIGHT;
            printf("Pedestrian light turned green\n");
            break;
        case YELLOW_LIGHT:
            *light_state = PEDESTRIAN_LIGHT;
            printf("Pedestrian light turned yellow\n");
            break;
        case PEDESTRIAN_LIGHT:
            *light_state = RED_LIGHT;
            printf("Pedestrian light turned red\n");
            break;
        default:
            printf("Invalid pedestrian light state\n");
    }
}

void main() {
    int light_state = RED_LIGHT;
    int pedestrian_light_state = RED_LIGHT;

    while(1) {
        sleep(LIGHT_DURATION);
        traffic_light(&light_state);

        sleep(PEDESTRIAN_DURATION);
        pedestrian_light(&pedestrian_light_state);
    }
}