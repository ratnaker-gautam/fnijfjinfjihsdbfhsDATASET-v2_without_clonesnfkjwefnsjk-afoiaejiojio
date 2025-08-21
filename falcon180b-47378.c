//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define NORTH_SOUTH 1
#define EAST_WEST 2

#define RED_TIME 5
#define YELLOW_TIME 3
#define GREEN_TIME 7

#define TOTAL_TIME (RED_TIME + YELLOW_TIME + GREEN_TIME)

void traffic_light(int direction, int state) {
    if (direction == NORTH_SOUTH) {
        if (state == RED) {
            printf("NS: Red light\n");
        } else if (state == YELLOW) {
            printf("NS: Yellow light\n");
        } else {
            printf("NS: Green light\n");
        }
    } else {
        if (state == RED) {
            printf("EW: Red light\n");
        } else if (state == YELLOW) {
            printf("EW: Yellow light\n");
        } else {
            printf("EW: Green light\n");
        }
    }
}

int main() {
    srand(time(NULL));

    int direction = rand() % 2;
    int state = rand() % 3;

    while (true) {
        traffic_light(direction, state);
        state = (state + 1) % 3;

        if (state == RED) {
            printf("Pedestrians crossing\n");
        }

        sleep(TOTAL_TIME);
    }

    return 0;
}