//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define PEDESTRIAN_LIGHT_RED 0
#define PEDESTRIAN_LIGHT_GREEN 1

int main() {
    int traffic_light_state = RED_LIGHT;
    int pedestrian_light_state = PEDESTRIAN_LIGHT_RED;
    int timer = 0;

    while(1) {
        timer++;

        if(timer == 10) {
            timer = 0;

            if(traffic_light_state == RED_LIGHT) {
                traffic_light_state = GREEN_LIGHT;
            } else if(traffic_light_state == GREEN_LIGHT) {
                traffic_light_state = YELLOW_LIGHT;
            } else {
                traffic_light_state = RED_LIGHT;
            }

            if(pedestrian_light_state == PEDESTRIAN_LIGHT_RED) {
                pedestrian_light_state = PEDESTRIAN_LIGHT_GREEN;
            } else if(pedestrian_light_state == PEDESTRIAN_LIGHT_GREEN) {
                pedestrian_light_state = PEDESTRIAN_LIGHT_RED;
            }
        }

        printf("Traffic light state: %d\n", traffic_light_state);
        printf("Pedestrian light state: %d\n", pedestrian_light_state);
        printf("\n");

        if(traffic_light_state == RED_LIGHT) {
            printf("Stop\n");
        } else if(traffic_light_state == YELLOW_LIGHT) {
            printf("Slow down\n");
        } else {
            printf("Go\n");
        }

        if(pedestrian_light_state == PEDESTRIAN_LIGHT_RED) {
            printf("Stop\n");
        } else {
            printf("Walk\n");
        }

        if(traffic_light_state == RED_LIGHT && pedestrian_light_state == PEDESTRIAN_LIGHT_RED) {
            printf("Crosswalk clear\n");
        } else {
            printf("Crosswalk occupied\n");
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}