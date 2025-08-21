//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_PEDESTRIAN_LIGHT 5
#define GREEN_PEDESTRIAN_LIGHT 6

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

void change_light(int* light) {
    switch(*light) {
        case RED_LIGHT:
            *light = GREEN_LIGHT;
            break;
        case GREEN_LIGHT:
            *light = YELLOW_LIGHT;
            break;
        case YELLOW_LIGHT:
            *light = RED_LIGHT;
            break;
        case RED_PEDESTRIAN_LIGHT:
            *light = GREEN_PEDESTRIAN_LIGHT;
            break;
        case GREEN_PEDESTRIAN_LIGHT:
            *light = RED_PEDESTRIAN_LIGHT;
            break;
        default:
            break;
    }
}

int main() {
    int traffic_light = RED_LIGHT;
    int pedestrian_light = RED_PEDESTRIAN_LIGHT;

    while(1) {
        printf("Current traffic light: ");
        if(traffic_light == RED_LIGHT) {
            printf("red\n");
        } else if(traffic_light == YELLOW_LIGHT) {
            printf("yellow\n");
        } else if(traffic_light == GREEN_LIGHT) {
            printf("green\n");
        }

        printf("Current pedestrian light: ");
        if(pedestrian_light == RED_PEDESTRIAN_LIGHT) {
            printf("red\n");
        } else if(pedestrian_light == GREEN_PEDESTRIAN_LIGHT) {
            printf("green\n");
        }

        change_light(&traffic_light);
        change_light(&pedestrian_light);

        usleep(LIGHT_CHANGE_INTERVAL * 1000000);
    }

    return 0;
}