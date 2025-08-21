//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_INTERVAL 5 // in seconds
#define PEDESTRIAN_INTERVAL 30 // in seconds

int main() {
    int light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    time_t start_time, end_time;

    srand(time(NULL));

    start_time = time(NULL);

    while(1) {
        end_time = time(NULL);
        if(difftime(end_time, start_time) >= LIGHT_INTERVAL) {
            start_time = end_time;
            light++;
            if(light > GREEN_LIGHT) {
                light = RED_LIGHT;
            }
        }

        if(difftime(end_time, start_time) >= PEDESTRIAN_INTERVAL) {
            start_time = end_time;
            pedestrian_light++;
            if(pedestrian_light > PEDESTRIAN_LIGHT) {
                pedestrian_light = PEDESTRIAN_LIGHT;
            }
        }

        printf("Current traffic light: ");
        switch(light) {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            default:
                printf("Unknown\n");
                break;
        }

        printf("Current pedestrian light: ");
        switch(pedestrian_light) {
            case PEDESTRIAN_LIGHT:
                printf("Stop\n");
                break;
            default:
                printf("Walk\n");
                break;
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}