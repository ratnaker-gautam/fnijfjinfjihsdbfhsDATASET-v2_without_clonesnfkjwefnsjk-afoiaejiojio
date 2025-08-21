//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define WAIT_TIME 5
#define CROSS_TIME 10

int main() {
    int light = GREEN_LIGHT;
    int pedestrianLight = PEDESTRIAN_LIGHT;
    int waitTime = WAIT_TIME;
    int crossTime = CROSS_TIME;

    while (1) {
        printf("Current light status: ");
        if (light == GREEN_LIGHT) {
            printf("Green\n");
        } else if (light == YELLOW_LIGHT) {
            printf("Yellow\n");
        } else if (light == RED_LIGHT) {
            printf("Red\n");
        } else {
            printf("Invalid light status\n");
        }

        printf("Current pedestrian light status: ");
        if (pedestrianLight == GREEN_LIGHT) {
            printf("Green\n");
        } else if (pedestrianLight == RED_LIGHT) {
            printf("Red\n");
        } else {
            printf("Invalid pedestrian light status\n");
        }

        if (light == GREEN_LIGHT && pedestrianLight == RED_LIGHT) {
            printf("Pedestrians waiting to cross\n");
        } else if (light == RED_LIGHT && pedestrianLight == GREEN_LIGHT) {
            printf("Cars waiting to cross\n");
        }

        if (light == GREEN_LIGHT) {
            light = YELLOW_LIGHT;
            waitTime--;
        } else if (light == YELLOW_LIGHT) {
            light = RED_LIGHT;
            waitTime--;
        } else if (light == RED_LIGHT) {
            light = GREEN_LIGHT;
            waitTime = WAIT_TIME;
        }

        if (pedestrianLight == GREEN_LIGHT) {
            pedestrianLight = YELLOW_LIGHT;
            crossTime--;
        } else if (pedestrianLight == YELLOW_LIGHT) {
            pedestrianLight = RED_LIGHT;
            crossTime--;
        } else if (pedestrianLight == RED_LIGHT) {
            pedestrianLight = GREEN_LIGHT;
            crossTime = CROSS_TIME;
        }

        if (waitTime == 0) {
            light = GREEN_LIGHT;
            waitTime = WAIT_TIME;
        }

        if (crossTime == 0) {
            pedestrianLight = RED_LIGHT;
            crossTime = CROSS_TIME;
        }

        sleep(1);
    }

    return 0;
}