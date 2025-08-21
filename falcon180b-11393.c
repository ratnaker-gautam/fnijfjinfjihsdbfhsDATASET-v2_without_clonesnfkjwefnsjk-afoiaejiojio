//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define NORTH_SOUTH 1
#define EAST_WEST 2

#define LIGHTS_PER_DIRECTION 3

int main() {
    int direction;
    srand(time(NULL));
    direction = rand() % 2;

    int lights[LIGHTS_PER_DIRECTION];
    for (int i = 0; i < LIGHTS_PER_DIRECTION; i++) {
        lights[i] = rand() % 3;
    }

    int current_light = 0;
    while (1) {
        printf("Current direction: ");
        if (direction == NORTH_SOUTH) {
            printf("North-South\n");
        } else {
            printf("East-West\n");
        }

        printf("Current light: ");
        if (lights[current_light] == RED_LIGHT) {
            printf("Red\n");
        } else if (lights[current_light] == YELLOW_LIGHT) {
            printf("Yellow\n");
        } else {
            printf("Green\n");
        }

        current_light++;
        if (current_light == LIGHTS_PER_DIRECTION) {
            current_light = 0;
        }

        int wait_time = rand() % 5 + 1;
        printf("Waiting %d seconds...\n", wait_time);
        sleep(wait_time);
    }

    return 0;
}