//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5
#define PEDESTRIAN_FLASHING 6

void traffic_light(int state) {
    switch(state) {
        case RED:
            printf("Traffic Light: Red\n");
            break;
        case YELLOW:
            printf("Traffic Light: Yellow\n");
            break;
        case GREEN:
            printf("Traffic Light: Green\n");
            break;
        case PEDESTRIAN_GREEN:
            printf("Traffic Light: Pedestrian Green\n");
            break;
        case PEDESTRIAN_RED:
            printf("Traffic Light: Pedestrian Red\n");
            break;
        case PEDESTRIAN_FLASHING:
            printf("Traffic Light: Pedestrian Flashing\n");
            break;
        default:
            printf("Invalid Traffic Light State\n");
            break;
    }
}

void main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int timer = 0;

    while(1) {
        traffic_light(state);
        traffic_light(pedestrian_state);

        if(state == RED) {
            printf("Cars Stopped\n");
        } else if(state == GREEN) {
            printf("Cars Moving\n");
        } else if(state == YELLOW) {
            printf("Cars Slowing Down\n");
        } else if(state == PEDESTRIAN_GREEN) {
            printf("Pedestrians Crossing\n");
        } else if(state == PEDESTRIAN_RED) {
            printf("Pedestrians Stopped\n");
        }

        if(timer++ % 100 == 0) {
            state = (state + 1) % 4;
            pedestrian_state = (pedestrian_state + 1) % 4;
            timer = 0;
        }
    }
}