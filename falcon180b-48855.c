//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_INTERVAL 5
#define PEDESTRIAN_INTERVAL 10

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int light_counter = 0;
    int pedestrian_counter = 0;

    while(1) {
        printf("Current light: ");
        switch(current_light) {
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
                printf("Invalid\n");
        }

        if(light_counter == LIGHT_INTERVAL) {
            current_light++;
            light_counter = 0;
        } else {
            light_counter++;
        }

        if(current_light == GREEN_LIGHT) {
            pedestrian_light = PEDESTRIAN_LIGHT;
        }

        printf("Pedestrian light: ");
        switch(pedestrian_light) {
            case PEDESTRIAN_LIGHT:
                printf("Stop\n");
                break;
            default:
                printf("Go\n");
        }

        if(pedestrian_counter == PEDESTRIAN_INTERVAL) {
            pedestrian_light++;
            pedestrian_counter = 0;
        } else {
            pedestrian_counter++;
        }

        if(pedestrian_light == GREEN_LIGHT) {
            current_light = RED_LIGHT;
        }

        sleep(1);
    }

    return 0;
}