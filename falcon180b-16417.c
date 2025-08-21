//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3

#define NORTH_SOUTH 1
#define EAST_WEST 2

int main() {
    int light = GREEN_LIGHT;
    int direction = NORTH_SOUTH;
    int counter = 0;

    while (1) {
        printf("Current light: ");
        switch (light) {
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case RED_LIGHT:
                printf("Red\n");
                break;
        }

        if (light == GREEN_LIGHT) {
            if (direction == NORTH_SOUTH) {
                printf("Current direction: North-South\n");
            } else {
                printf("Current direction: East-West\n");
            }
            counter++;
            if (counter == 10) {
                light = YELLOW_LIGHT;
                counter = 0;
            }
        } else if (light == YELLOW_LIGHT) {
            printf("Get ready to stop!\n");
            light = RED_LIGHT;
        } else if (light == RED_LIGHT) {
            printf("Stop!\n");
            if (direction == NORTH_SOUTH) {
                printf("Current direction: East-West\n");
            } else {
                printf("Current direction: North-South\n");
            }
            counter++;
            if (counter == 10) {
                light = GREEN_LIGHT;
                counter = 0;
            }
        }

        sleep(1);
    }

    return 0;
}