//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20
#define PEDESTRIAN_TIME 15

int main() {
    int light = RED_LIGHT;
    int count = 0;
    int pedestrian_count = 0;
    int pedestrian_light = PEDESTRIAN_LIGHT;

    while (1) {
        printf("Current light: %d\n", light);

        switch (light) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                count = 0;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                count++;
                if (count == YELLOW_TIME) {
                    light = GREEN_LIGHT;
                    count = 0;
                }
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                count++;
                if (count == GREEN_TIME) {
                    light = YELLOW_LIGHT;
                    count = 0;
                }
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on.\n");
                pedestrian_count++;
                if (pedestrian_count == PEDESTRIAN_TIME) {
                    pedestrian_light = RED_LIGHT;
                    pedestrian_count = 0;
                }
                break;
        }

        if (light == RED_LIGHT && pedestrian_light == RED_LIGHT) {
            printf("All lights are red.\n");
        } else if (light == GREEN_LIGHT && pedestrian_light == RED_LIGHT) {
            printf("Cars can go, pedestrians must stop.\n");
        } else if (light == RED_LIGHT && pedestrian_light == GREEN_LIGHT) {
            printf("Cars must stop, pedestrians can go.\n");
        } else if (light == YELLOW_LIGHT && pedestrian_light == RED_LIGHT) {
            printf("Cars must stop soon, pedestrians must stop.\n");
        } else if (light == YELLOW_LIGHT && pedestrian_light == GREEN_LIGHT) {
            printf("Cars must stop soon, pedestrians can go.\n");
        } else if (light == GREEN_LIGHT && pedestrian_light == YELLOW_LIGHT) {
            printf("Cars can go, pedestrians must stop soon.\n");
        } else if (light == RED_LIGHT && pedestrian_light == YELLOW_LIGHT) {
            printf("Cars must stop, pedestrians must stop soon.\n");
        }

        sleep(1);
    }

    return 0;
}