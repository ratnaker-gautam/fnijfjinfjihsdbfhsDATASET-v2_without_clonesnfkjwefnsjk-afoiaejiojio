//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_DURATION 5 // in seconds
#define PEDESTRIAN_DURATION 10 // in seconds
#define TOTAL_DURATION (LIGHT_DURATION + PEDESTRIAN_DURATION)

int main(int argc, char *argv[]) {
    int light = GREEN_LIGHT;
    int pedestrian_light = RED_LIGHT;
    int duration = TOTAL_DURATION;

    while(1) {
        switch(light) {
            case GREEN_LIGHT:
                printf("Green light on\n");
                duration--;
                if(duration == LIGHT_DURATION) {
                    light = YELLOW_LIGHT;
                    duration = TOTAL_DURATION;
                }
                break;
            case YELLOW_LIGHT:
                printf("Yellow light on\n");
                duration--;
                if(duration == 0) {
                    light = RED_LIGHT;
                    duration = TOTAL_DURATION;
                    pedestrian_light = PEDESTRIAN_LIGHT;
                }
                break;
            case RED_LIGHT:
                printf("Red light on\n");
                duration--;
                if(duration == 0) {
                    light = GREEN_LIGHT;
                    duration = TOTAL_DURATION;
                    pedestrian_light = RED_LIGHT;
                }
                break;
            default:
                break;
        }

        switch(pedestrian_light) {
            case RED_LIGHT:
                printf("Pedestrian light red\n");
                duration--;
                if(duration == 0) {
                    pedestrian_light = GREEN_LIGHT;
                    duration = PEDESTRIAN_DURATION;
                }
                break;
            case GREEN_LIGHT:
                printf("Pedestrian light green\n");
                duration--;
                if(duration == 0) {
                    pedestrian_light = RED_LIGHT;
                    duration = PEDESTRIAN_DURATION;
                }
                break;
            default:
                break;
        }

        if(duration == 0) {
            duration = TOTAL_DURATION;
        }

        sleep(1);
    }

    return 0;
}