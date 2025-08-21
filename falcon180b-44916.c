//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 30
#define PEDESTRIAN_LIGHT_DURATION 5

enum light_state {
    RED_LIGHT,
    GREEN_LIGHT,
    PEDESTRIAN_LIGHT,
    YELLOW_LIGHT
};

void change_light(enum light_state state) {
    switch(state) {
        case RED_LIGHT:
            printf("Red light is on!\n");
            break;
        case GREEN_LIGHT:
            printf("Green light is on!\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("Pedestrian light is on!\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light is on!\n");
            break;
        default:
            printf("Invalid light state!\n");
    }
}

int main() {
    enum light_state current_light = RED_LIGHT;
    int red_light_duration = RED_LIGHT_DURATION;
    int green_light_duration = GREEN_LIGHT_DURATION;
    int pedestrian_light_duration = PEDESTRIAN_LIGHT_DURATION;

    while(1) {
        change_light(current_light);

        if(current_light == RED_LIGHT) {
            printf("Cars must stop!\n");
        } else if(current_light == GREEN_LIGHT) {
            printf("Cars can go!\n");
        } else if(current_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrians can cross!\n");
        }

        if(current_light == RED_LIGHT) {
            current_light = GREEN_LIGHT;
        } else if(current_light == GREEN_LIGHT) {
            current_light = YELLOW_LIGHT;
        } else if(current_light == YELLOW_LIGHT) {
            current_light = RED_LIGHT;
        }

        if(current_light == RED_LIGHT) {
            sleep(red_light_duration);
        } else if(current_light == GREEN_LIGHT) {
            sleep(green_light_duration);
        } else if(current_light == PEDESTRIAN_LIGHT) {
            sleep(pedestrian_light_duration);
        }
    }

    return 0;
}