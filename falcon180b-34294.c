//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_INTERVAL 5
#define TOTAL_LIGHTS 6
#define PEDESTRIAN_LIGHT_TIME 10

int main() {
    int current_light = RED_LIGHT;
    int light_counter = 0;
    int pedestrian_light = 0;
    int pedestrian_light_counter = 0;
    int pedestrian_light_on = 0;

    srand(time(NULL));

    printf("Traffic Light Controller\n");

    while (1) {
        printf("Current Light: ");
        if (current_light == RED_LIGHT) {
            printf("Red\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Yellow\n");
        } else {
            printf("Green\n");
        }

        printf("Pedestrian Light: ");
        if (pedestrian_light_on) {
            printf("On\n");
        } else {
            printf("Off\n");
        }

        if (light_counter == LIGHT_INTERVAL) {
            current_light++;
            light_counter = 0;
        }

        if (current_light == GREEN_LIGHT) {
            pedestrian_light_on = 1;
        } else {
            pedestrian_light_on = 0;
        }

        if (pedestrian_light_on && pedestrian_light_counter == PEDESTRIAN_LIGHT_TIME) {
            pedestrian_light_on = 0;
        }

        if (pedestrian_light_on && pedestrian_light == 0) {
            pedestrian_light = 1;
        }

        if (!pedestrian_light_on && pedestrian_light == 1) {
            pedestrian_light = 0;
        }

        if (pedestrian_light_counter == LIGHT_INTERVAL) {
            pedestrian_light_counter = 0;
        }

        light_counter++;
        pedestrian_light_counter++;

        if (current_light == TOTAL_LIGHTS) {
            current_light = RED_LIGHT;
        }

        if (pedestrian_light_counter == LIGHT_INTERVAL) {
            pedestrian_light_counter = 0;
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}