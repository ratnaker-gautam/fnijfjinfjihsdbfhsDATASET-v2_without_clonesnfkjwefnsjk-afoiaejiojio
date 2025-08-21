//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 3
#define GREEN_LIGHT_TIME 20
#define PEDESTRIAN_LIGHT_TIME 10

int main() {
    int light = RED_LIGHT;
    int pedestrianLight = PEDESTRIAN_LIGHT;
    int timer = 0;
    int pedestrianTimer = 0;

    while (1) {
        switch (light) {
            case RED_LIGHT:
                printf("The traffic light is red.\n");
                if (timer == RED_LIGHT_TIME) {
                    light = GREEN_LIGHT;
                    timer = 0;
                    pedestrianLight = PEDESTRIAN_LIGHT;
                    pedestrianTimer = 0;
                } else {
                    timer++;
                }
                break;
            case YELLOW_LIGHT:
                printf("The traffic light is yellow.\n");
                if (timer == YELLOW_LIGHT_TIME) {
                    light = RED_LIGHT;
                    timer = 0;
                    pedestrianLight = PEDESTRIAN_LIGHT;
                    pedestrianTimer = 0;
                } else {
                    timer++;
                }
                break;
            case GREEN_LIGHT:
                printf("The traffic light is green.\n");
                if (timer == GREEN_LIGHT_TIME) {
                    light = YELLOW_LIGHT;
                    timer = 0;
                    pedestrianLight = PEDESTRIAN_LIGHT;
                    pedestrianTimer = 0;
                } else {
                    timer++;
                }
                break;
            case PEDESTRIAN_LIGHT:
                printf("The pedestrian light is on.\n");
                if (pedestrianTimer == PEDESTRIAN_LIGHT_TIME) {
                    pedestrianLight = RED_LIGHT;
                    pedestrianTimer = 0;
                } else {
                    pedestrianTimer++;
                }
                break;
        }

        if (light == RED_LIGHT) {
            printf("The pedestrian light is off.\n");
        } else if (light == YELLOW_LIGHT) {
            printf("The pedestrian light is flashing.\n");
        } else {
            printf("The pedestrian light is on.\n");
        }

        usleep(100000);
    }

    return 0;
}