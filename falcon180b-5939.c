//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3
#define PEDESTRIAN 4

#define GREEN_TIME 10
#define YELLOW_TIME 3
#define RED_TIME 15
#define PEDESTRIAN_TIME 25

int main() {
    int state = GREEN;
    int timer = GREEN_TIME;
    int pedestrian_timer = 0;

    while (1) {
        if (state == GREEN) {
            printf("Traffic light is green.\n");
            timer--;
            if (timer == 0) {
                state = YELLOW;
                timer = YELLOW_TIME;
            }
        } else if (state == YELLOW) {
            printf("Traffic light is yellow.\n");
            timer--;
            if (timer == 0) {
                state = RED;
                timer = RED_TIME;
            }
        } else if (state == RED) {
            printf("Traffic light is red.\n");
            timer--;
            if (timer == 0) {
                state = GREEN;
                timer = GREEN_TIME;
            }
        } else if (state == PEDESTRIAN) {
            printf("Pedestrian crossing is active.\n");
            pedestrian_timer--;
            if (pedestrian_timer == 0) {
                state = GREEN;
                pedestrian_timer = 0;
            }
        }

        if (state == PEDESTRIAN && timer == 0) {
            state = PEDESTRIAN;
            pedestrian_timer = PEDESTRIAN_TIME;
        }

        if (state == PEDESTRIAN && pedestrian_timer == 0) {
            state = GREEN;
            pedestrian_timer = 0;
        }

        if (state == GREEN && timer == 0) {
            state = YELLOW;
            timer = YELLOW_TIME;
        }

        if (state == YELLOW && timer == 0) {
            state = RED;
            timer = RED_TIME;
        }

        if (state == RED && timer == 0) {
            state = GREEN;
            timer = GREEN_TIME;
        }

        if (state == PEDESTRIAN && timer == 0) {
            state = GREEN;
            timer = GREEN_TIME;
        }

        sleep(1);
    }

    return 0;
}