//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 30
#define PEDESTRIAN_LIGHT_DURATION 20

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int light_duration = RED_LIGHT_DURATION;

    printf("Traffic light controller started.\n");

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                break;
            default:
                printf("Invalid light state.\n");
        }

        if (current_light == RED_LIGHT && pedestrian_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrian light is also red.\n");
        } else if (current_light == GREEN_LIGHT && pedestrian_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrian light is also green.\n");
        } else {
            printf("Pedestrian light is off.\n");
        }

        if (light_duration == 0) {
            switch (current_light) {
                case RED_LIGHT:
                    current_light = GREEN_LIGHT;
                    pedestrian_light = PEDESTRIAN_LIGHT;
                    light_duration = GREEN_LIGHT_DURATION;
                    break;
                case YELLOW_LIGHT:
                    current_light = RED_LIGHT;
                    pedestrian_light = PEDESTRIAN_LIGHT;
                    light_duration = RED_LIGHT_DURATION;
                    break;
                case GREEN_LIGHT:
                    current_light = YELLOW_LIGHT;
                    pedestrian_light = PEDESTRIAN_LIGHT;
                    light_duration = YELLOW_LIGHT_DURATION;
                    break;
                default:
                    current_light = RED_LIGHT;
                    pedestrian_light = PEDESTRIAN_LIGHT;
                    light_duration = RED_LIGHT_DURATION;
                    break;
            }
        } else {
            light_duration--;
        }

        sleep(1);
    }

    return 0;
}