//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define RED_TIME 15
#define YELLOW_TIME 5
#define GREEN_TIME 25
#define PEDESTRIAN_TIME 30
#define TOTAL_TIME (RED_TIME + YELLOW_TIME + GREEN_TIME + PEDESTRIAN_TIME)

void traffic_light_controller(int state) {
    switch (state) {
        case RED:
            printf("Traffic light is red\n");
            break;
        case YELLOW:
            printf("Traffic light is yellow\n");
            break;
        case GREEN:
            printf("Traffic light is green\n");
            break;
        case PEDESTRIAN:
            printf("Traffic light is for pedestrian\n");
            break;
    }
}

void main() {
    int state = RED;
    int count = 0;
    int pedestrian_count = 0;

    while (1) {
        traffic_light_controller(state);

        if (state == RED) {
            count = 0;
        } else if (state == GREEN || state == PEDESTRIAN) {
            count++;

            if (count == GREEN_TIME) {
                state = YELLOW;
                count = 0;
            }
        } else if (state == YELLOW) {
            count++;

            if (count == YELLOW_TIME) {
                state = RED;
                count = 0;
            }
        }

        if (state == PEDESTRIAN) {
            pedestrian_count++;

            if (pedestrian_count == PEDESTRIAN_TIME) {
                state = RED;
                pedestrian_count = 0;
            }
        }

        sleep(1);
    }
}