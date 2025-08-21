//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define GREEN 2
#define YELLOW 3

#define RED_TIME 10
#define GREEN_TIME 20
#define YELLOW_TIME 5

int main() {
    int state = RED;
    int timer = RED_TIME;
    int light = 0;
    int green_time = GREEN_TIME;

    while (1) {
        system("clear");
        printf("Current State: ");
        if (state == RED) {
            printf("Red\n");
        } else if (state == GREEN) {
            printf("Green\n");
        } else if (state == YELLOW) {
            printf("Yellow\n");
        }

        printf("Green Time: %d\n", green_time);

        if (state == RED) {
            light = 0;
            state = GREEN;
        } else if (state == GREEN) {
            light = 1;
            state = YELLOW;
        } else if (state == YELLOW) {
            light = 2;
            state = RED;
        }

        if (timer > 0) {
            timer--;
        } else {
            switch (state) {
                case RED:
                    state = GREEN;
                    green_time = GREEN_TIME;
                    timer = GREEN_TIME;
                    break;
                case GREEN:
                    state = YELLOW;
                    green_time = YELLOW_TIME;
                    timer = YELLOW_TIME;
                    break;
                case YELLOW:
                    state = RED;
                    green_time = RED_TIME;
                    timer = RED_TIME;
                    break;
            }
        }

        if (light == 0) {
            printf("Red Light On\n");
        } else if (light == 1) {
            printf("Green Light On\n");
        } else if (light == 2) {
            printf("Yellow Light On\n");
        }

        printf("Press any key to continue\n");
        getchar();
    }

    return 0;
}