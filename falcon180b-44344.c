//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4

#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20
#define PEDESTRIAN_TIME 10

int main() {
    int state = RED;
    int count = 0;
    int pedestrian_count = 0;

    while (1) {
        printf("Current state: ");

        switch (state) {
            case RED:
                printf("Red\n");
                break;

            case YELLOW:
                printf("Yellow\n");
                break;

            case GREEN:
                printf("Green\n");
                break;

            case PEDESTRIAN:
                printf("Pedestrian\n");
                break;

            default:
                printf("Invalid state\n");
        }

        if (state == RED) {
            count = 0;
        } else if (state == YELLOW) {
            count++;

            if (count >= YELLOW_TIME) {
                state = RED;
                count = 0;
            }
        } else if (state == GREEN) {
            count++;

            if (count >= GREEN_TIME) {
                state = YELLOW;
                count = 0;
            }
        } else if (state == PEDESTRIAN) {
            pedestrian_count++;

            if (pedestrian_count >= PEDESTRIAN_TIME) {
                state = GREEN;
                pedestrian_count = 0;
            }
        }

        usleep(1000000); // Sleep for 1 second
    }

    return 0;
}