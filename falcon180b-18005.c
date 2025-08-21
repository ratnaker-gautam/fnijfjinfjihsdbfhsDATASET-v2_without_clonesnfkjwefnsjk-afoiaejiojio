//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define NORTH_SOUTH 1
#define EAST_WEST 2

int main() {
    int direction = NORTH_SOUTH;
    int state = RED;
    int count = 0;

    while (1) {
        system("clear");
        printf("Traffic Light Controller\n");
        printf("Direction: ");
        if (direction == NORTH_SOUTH) {
            printf("North-South\n");
        } else {
            printf("East-West\n");
        }
        printf("State: ");
        if (state == RED) {
            printf("Red\n");
        } else if (state == YELLOW) {
            printf("Yellow\n");
        } else {
            printf("Green\n");
        }
        printf("Countdown: %d\n", count);

        if (state == RED) {
            if (direction == NORTH_SOUTH) {
                printf("No traffic allowed from North to South\n");
            } else {
                printf("No traffic allowed from East to West\n");
            }
        } else if (state == YELLOW) {
            if (direction == NORTH_SOUTH) {
                printf("Prepare to stop. North-South traffic will stop soon.\n");
            } else {
                printf("Prepare to stop. East-West traffic will stop soon.\n");
            }
        } else if (state == GREEN) {
            if (direction == NORTH_SOUTH) {
                printf("North-South traffic allowed to proceed.\n");
            } else {
                printf("East-West traffic allowed to proceed.\n");
            }
        }

        if (state == RED && count == 0) {
            state = GREEN;
            count = 10;
        } else if (state == GREEN && count == 0) {
            state = YELLOW;
            count = 3;
        } else if (state == YELLOW && count == 0) {
            state = RED;
            count = 0;
        }

        count--;
        sleep(1);
    }

    return 0;
}