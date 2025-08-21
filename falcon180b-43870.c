//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_CHANGE_INTERVAL 5

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_state = 0;
    int timer = 0;

    while (1) {
        if (light_state == RED_LIGHT) {
            printf("Traffic light is red\n");
            if (pedestrian_state == 1) {
                printf("Pedestrians are crossing\n");
            } else {
                printf("No pedestrians are crossing\n");
            }
        } else if (light_state == YELLOW_LIGHT) {
            printf("Traffic light is yellow\n");
        } else {
            printf("Traffic light is green\n");
        }

        if (timer == LIGHT_CHANGE_INTERVAL) {
            timer = 0;
            if (light_state == RED_LIGHT) {
                light_state = GREEN_LIGHT;
                printf("Light changed to green\n");
            } else if (light_state == GREEN_LIGHT) {
                light_state = YELLOW_LIGHT;
                printf("Light changed to yellow\n");
            } else {
                light_state = RED_LIGHT;
                printf("Light changed to red\n");
            }
        }

        if (light_state == GREEN_LIGHT && pedestrian_state == 1) {
            printf("Pedestrians are crossing\n");
        } else {
            printf("No pedestrians are crossing\n");
        }

        if (light_state == RED_LIGHT && pedestrian_state == 0) {
            printf("Pedestrians are waiting\n");
        } else {
            printf("No pedestrians are waiting\n");
        }

        timer++;
        sleep(1);
    }

    return 0;
}