//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define GREEN 2
#define YELLOW 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int timer = 0;

    while (1) {
        printf("Current state: ");
        switch (state) {
            case RED:
                printf("Red light\n");
                break;
            case GREEN:
                printf("Green light\n");
                break;
            case YELLOW:
                printf("Yellow light\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green light\n");
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian red light\n");
                break;
            default:
                printf("Invalid state\n");
        }

        if (timer >= 10) {
            if (state == RED) {
                state = GREEN;
            } else if (state == GREEN) {
                state = YELLOW;
            } else if (state == YELLOW) {
                state = RED;
            } else if (state == PEDESTRIAN_GREEN) {
                state = PEDESTRIAN_RED;
            } else if (state == PEDESTRIAN_RED) {
                state = PEDESTRIAN_GREEN;
            }

            timer = 0;
        }

        if (state == RED) {
            pedestrian_state = PEDESTRIAN_RED;
        } else if (state == GREEN) {
            pedestrian_state = PEDESTRIAN_GREEN;
        }

        if (pedestrian_state == PEDESTRIAN_GREEN) {
            timer++;
        } else {
            timer = 0;
        }

        if (timer >= 10) {
            pedestrian_state = PEDESTRIAN_RED;
        }

        sleep(1);
    }

    return 0;
}