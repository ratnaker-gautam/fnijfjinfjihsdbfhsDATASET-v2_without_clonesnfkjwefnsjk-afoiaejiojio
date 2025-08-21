//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int main() {
    int current_light = RED_LIGHT;
    int duration_red = 10;
    int duration_yellow = 3;
    int duration_green = 20;
    int total_duration = duration_red + duration_yellow + duration_green;
    int current_duration = duration_red;

    printf("Traffic Light Controller\n");

    while(1) {
        switch(current_light) {
            case RED_LIGHT:
                printf("Red light on\n");
                break;

            case YELLOW_LIGHT:
                printf("Yellow light on\n");
                break;

            case GREEN_LIGHT:
                printf("Green light on\n");
                break;

            default:
                printf("Invalid light state\n");
        }

        sleep(current_duration);

        if(current_light == RED_LIGHT) {
            current_light = YELLOW_LIGHT;
            current_duration = duration_yellow;
        } else if(current_light == YELLOW_LIGHT) {
            current_light = GREEN_LIGHT;
            current_duration = duration_green;
        } else if(current_light == GREEN_LIGHT) {
            current_light = RED_LIGHT;
            current_duration = duration_red;
        }

        if(current_duration == 0) {
            current_duration = total_duration;
        }
    }

    return 0;
}