//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_RED;
    int green_time = 30;
    int yellow_time = 5;
    int red_time = 30;
    int pedestrian_green_time = 15;
    int pedestrian_red_time = 30;
    int total_cycle_time = green_time + yellow_time + red_time;
    int pedestrian_cycle_time = pedestrian_green_time + pedestrian_red_time;

    printf("Traffic light controller started.\n");

    while(1) {
        switch(current_light) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green light is on.\n");
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian red light is on.\n");
                break;
            default:
                printf("Invalid light.\n");
        }

        if(current_light == RED_LIGHT) {
            printf("Switching to green light.\n");
            current_light = GREEN_LIGHT;
            pedestrian_light = PEDESTRIAN_RED;
        } else if(current_light == GREEN_LIGHT) {
            printf("Switching to yellow light.\n");
            current_light = YELLOW_LIGHT;
            pedestrian_light = PEDESTRIAN_RED;
        } else if(current_light == YELLOW_LIGHT) {
            printf("Switching to red light.\n");
            current_light = RED_LIGHT;
            pedestrian_light = PEDESTRIAN_GREEN;
        } else if(current_light == PEDESTRIAN_GREEN) {
            printf("Switching to red pedestrian light.\n");
            current_light = RED_LIGHT;
            pedestrian_light = PEDESTRIAN_RED;
        } else if(current_light == PEDESTRIAN_RED) {
            printf("Switching to green pedestrian light.\n");
            current_light = GREEN_LIGHT;
            pedestrian_light = PEDESTRIAN_GREEN;
        }

        if(total_cycle_time > 0) {
            total_cycle_time--;
        }

        if(pedestrian_cycle_time > 0) {
            pedestrian_cycle_time--;
        }

        sleep(1);
    }

    return 0;
}