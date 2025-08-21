//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_DELAY 3

int main() {
    int traffic_light_state = RED_LIGHT;
    int pedestrian_light_state = PEDESTRIAN_LIGHT;
    int light_change_counter = 0;

    while (1) {
        switch (traffic_light_state) {
            case RED_LIGHT:
                printf("Traffic light is red.\n");
                break;
            case YELLOW_LIGHT:
                printf("Traffic light is yellow.\n");
                break;
            case GREEN_LIGHT:
                printf("Traffic light is green.\n");
                break;
            default:
                printf("Invalid traffic light state.\n");
        }

        switch (pedestrian_light_state) {
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on.\n");
                break;
            default:
                printf("Pedestrian light is off.\n");
        }

        usleep(LIGHT_CHANGE_DELAY * 1000000);
        light_change_counter++;

        if (light_change_counter == 10) {
            traffic_light_state = (traffic_light_state + 1) % 3;
            pedestrian_light_state = (pedestrian_light_state + 1) % 2;
            light_change_counter = 0;
        }
    }

    return 0;
}