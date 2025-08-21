//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_INTERVAL 10 // in seconds
#define PEDESTRIAN_INTERVAL 30 // in seconds

void traffic_light(int light) {
    switch(light) {
        case RED_LIGHT:
            printf("Traffic light is RED\n");
            break;
        case YELLOW_LIGHT:
            printf("Traffic light is YELLOW\n");
            break;
        case GREEN_LIGHT:
            printf("Traffic light is GREEN\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("Pedestrian light is on\n");
            break;
        default:
            printf("Invalid light\n");
    }
}

void pedestrian_light() {
    printf("Pedestrian light is on\n");
}

int main() {
    int light = RED_LIGHT;
    int pedestrian_light_on = 0;

    while(1) {
        if(light == RED_LIGHT) {
            printf("Stopping cars\n");
        } else if(light == YELLOW_LIGHT) {
            printf("Cars slowing down\n");
        } else if(light == GREEN_LIGHT) {
            printf("Cars moving\n");
        } else if(light == PEDESTRIAN_LIGHT) {
            printf("Stopping cars for pedestrians\n");
        }

        if(light == RED_LIGHT || light == YELLOW_LIGHT || light == PEDESTRIAN_LIGHT) {
            pedestrian_light();
        }

        if(light == RED_LIGHT &&!pedestrian_light_on) {
            pedestrian_light_on = 1;
        } else if(light == GREEN_LIGHT && pedestrian_light_on) {
            pedestrian_light_on = 0;
        }

        if(light == RED_LIGHT) {
            light = GREEN_LIGHT;
        } else if(light == GREEN_LIGHT) {
            light = YELLOW_LIGHT;
        } else if(light == YELLOW_LIGHT) {
            light = RED_LIGHT;
        }

        sleep(LIGHT_INTERVAL);
    }

    return 0;
}