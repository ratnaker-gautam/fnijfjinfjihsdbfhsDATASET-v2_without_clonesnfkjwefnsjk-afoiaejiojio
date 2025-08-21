//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define RED_LIGHT_TIME 20
#define YELLOW_LIGHT_TIME 5
#define GREEN_LIGHT_TIME 30
#define PEDESTRIAN_LIGHT_TIME 15

int main() {
    int current_light = RED_LIGHT;
    time_t start_time, end_time;
    int duration;

    printf("Traffic Light Controller started...\n");

    while(1) {
        switch(current_light) {
            case RED_LIGHT:
                printf("Red light is on...\n");
                duration = RED_LIGHT_TIME;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on...\n");
                duration = YELLOW_LIGHT_TIME;
                break;
            case GREEN_LIGHT:
                printf("Green light is on...\n");
                duration = GREEN_LIGHT_TIME;
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on...\n");
                duration = PEDESTRIAN_LIGHT_TIME;
                break;
            default:
                printf("Invalid light...\n");
                exit(1);
        }

        start_time = time(NULL);
        while(duration--) {
            printf(".");
            fflush(stdout);
            if(duration == 0) {
                switch(current_light) {
                    case RED_LIGHT:
                        current_light = GREEN_LIGHT;
                        break;
                    case YELLOW_LIGHT:
                        current_light = RED_LIGHT;
                        break;
                    case GREEN_LIGHT:
                        current_light = YELLOW_LIGHT;
                        break;
                    case PEDESTRIAN_LIGHT:
                        current_light = RED_LIGHT;
                        break;
                }
                duration = RED_LIGHT_TIME;
            }
            end_time = time(NULL);
            if(difftime(end_time, start_time) >= duration) {
                break;
            }
        }
        printf("\n");
    }

    return 0;
}