//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
/* Traffic Light Controller */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

int main() {
    int currentState = RED;
    int nextState = GREEN;
    int pedestrianState = PEDESTRIAN_RED;
    int timer = 0;

    while (1) {
        timer++;

        /* Change traffic light state */
        if (timer == 10) {
            currentState = nextState;
            nextState = (currentState == GREEN)? RED : GREEN;
            timer = 0;

            if (currentState == RED) {
                printf("Traffic light is red.\n");
            } else if (currentState == GREEN) {
                printf("Traffic light is green.\n");
            } else if (currentState == YELLOW) {
                printf("Traffic light is yellow.\n");
            }
        }

        /* Change pedestrian light state */
        if (timer == 5) {
            pedestrianState = (pedestrianState == PEDESTRIAN_RED)? PEDESTRIAN_GREEN : PEDESTRIAN_RED;
            timer = 0;

            if (pedestrianState == PEDESTRIAN_RED) {
                printf("Pedestrian light is red.\n");
            } else if (pedestrianState == PEDESTRIAN_GREEN) {
                printf("Pedestrian light is green.\n");
            }
        }

        sleep(1);
    }

    return 0;
}