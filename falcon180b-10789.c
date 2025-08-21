//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define CROSS_ROAD_DELAY 5
#define PEDESTRIAN_DELAY 10

int main() {
    int state = RED;
    int cross_road_timer = 0;
    int pedestrian_timer = 0;

    while (1) {
        switch (state) {
            case RED:
                printf("Traffic light is red.\n");
                if (cross_road_timer == CROSS_ROAD_DELAY) {
                    state = GREEN;
                    cross_road_timer = 0;
                    pedestrian_timer = PEDESTRIAN_DELAY;
                } else {
                    cross_road_timer++;
                }
                break;
            case YELLOW:
                printf("Traffic light is yellow.\n");
                if (cross_road_timer == CROSS_ROAD_DELAY) {
                    state = RED;
                    cross_road_timer = 0;
                    pedestrian_timer = PEDESTRIAN_DELAY;
                } else {
                    cross_road_timer++;
                }
                break;
            case GREEN:
                printf("Traffic light is green.\n");
                if (cross_road_timer == CROSS_ROAD_DELAY) {
                    state = YELLOW;
                    cross_road_timer = 0;
                    pedestrian_timer = PEDESTRIAN_DELAY;
                } else {
                    cross_road_timer++;
                }
                break;
            default:
                printf("Invalid state.\n");
                exit(EXIT_FAILURE);
        }

        if (state == GREEN && pedestrian_timer == PEDESTRIAN_DELAY) {
            printf("Pedestrians can cross the road.\n");
            pedestrian_timer = 0;
        } else {
            pedestrian_timer++;
        }

        sleep(1);
    }

    return 0;
}