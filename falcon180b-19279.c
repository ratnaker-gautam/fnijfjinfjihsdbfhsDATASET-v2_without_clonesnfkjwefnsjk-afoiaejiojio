//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define NORTH_SOUTH 0
#define EAST_WEST 1

int main() {
    int current_light = GREEN;
    int direction = NORTH_SOUTH;
    int count = 0;

    while (1) {
        printf("Current light: %s\n", current_light == GREEN? "Green" : current_light == YELLOW? "Yellow" : "Red");
        printf("Current direction: %s\n", direction == NORTH_SOUTH? "North-South" : "East-West");
        printf("Countdown: %d\n", --count);

        if (count == 0) {
            if (current_light == GREEN && direction == NORTH_SOUTH) {
                current_light = YELLOW;
                direction = EAST_WEST;
            } else if (current_light == GREEN && direction == EAST_WEST) {
                current_light = YELLOW;
                direction = NORTH_SOUTH;
            } else if (current_light == YELLOW && direction == NORTH_SOUTH) {
                current_light = RED;
                direction = EAST_WEST;
            } else if (current_light == YELLOW && direction == EAST_WEST) {
                current_light = RED;
                direction = NORTH_SOUTH;
            } else if (current_light == RED && direction == NORTH_SOUTH) {
                current_light = GREEN;
                direction = EAST_WEST;
            } else if (current_light == RED && direction == EAST_WEST) {
                current_light = GREEN;
                direction = NORTH_SOUTH;
            }

            count = 10;
        }

        sleep(1);
    }

    return 0;
}