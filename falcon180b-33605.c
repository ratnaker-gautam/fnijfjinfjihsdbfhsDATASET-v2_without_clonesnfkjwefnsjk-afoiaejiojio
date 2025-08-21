//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

int main() {
    int state = RED;
    int pedestrianState = PEDESTRIAN_RED;
    int timer = 0;
    int cycleTime = 60; // seconds
    int pedestrianCycleTime = 20; // seconds

    while (1) {
        timer++;
        if (timer == cycleTime) {
            timer = 0;
            if (state == RED) {
                state = GREEN;
                pedestrianState = PEDESTRIAN_RED;
            } else if (state == GREEN) {
                state = YELLOW;
                pedestrianState = PEDESTRIAN_GREEN;
            } else if (state == YELLOW) {
                state = RED;
                pedestrianState = PEDESTRIAN_RED;
            }
        } else if (timer == pedestrianCycleTime) {
            timer = 0;
            if (pedestrianState == PEDESTRIAN_RED) {
                pedestrianState = PEDESTRIAN_GREEN;
            } else if (pedestrianState == PEDESTRIAN_GREEN) {
                pedestrianState = PEDESTRIAN_RED;
            }
        }
        printf("Traffic light state: ");
        switch (state) {
            case RED:
                printf("red\n");
                break;
            case YELLOW:
                printf("yellow\n");
                break;
            case GREEN:
                printf("green\n");
                break;
            default:
                printf("unknown\n");
                break;
        }
        printf("Pedestrian crossing state: ");
        switch (pedestrianState) {
            case PEDESTRIAN_RED:
                printf("red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("green\n");
                break;
            default:
                printf("unknown\n");
                break;
        }
        sleep(1);
    }
    return 0;
}