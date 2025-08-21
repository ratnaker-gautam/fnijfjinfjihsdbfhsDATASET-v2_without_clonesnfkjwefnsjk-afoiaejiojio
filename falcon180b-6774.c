//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 5
#define GREEN_LIGHT_TIME 15

int main() {
    int current_light = RED_LIGHT;
    int light_time = RED_LIGHT_TIME;

    printf("Traffic Light Controller\n");

    while(1) {
        switch(current_light) {
            case RED_LIGHT:
                printf("Red Light on for %d seconds.\n", light_time);
                break;
            case YELLOW_LIGHT:
                printf("Yellow Light on for %d seconds.\n", light_time);
                break;
            case GREEN_LIGHT:
                printf("Green Light on for %d seconds.\n", light_time);
                break;
        }

        sleep(light_time);

        switch(current_light) {
            case RED_LIGHT:
                current_light = YELLOW_LIGHT;
                light_time = YELLOW_LIGHT_TIME;
                break;
            case YELLOW_LIGHT:
                current_light = GREEN_LIGHT;
                light_time = GREEN_LIGHT_TIME;
                break;
            case GREEN_LIGHT:
                current_light = RED_LIGHT;
                light_time = RED_LIGHT_TIME;
                break;
        }
    }

    return 0;
}