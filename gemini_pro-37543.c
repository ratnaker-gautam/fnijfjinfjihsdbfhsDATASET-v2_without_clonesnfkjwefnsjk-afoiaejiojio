//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

int main() {
    srand(time(NULL));

    int direction = NORTH;
    int x = 0, y = 0;

    printf("The robot starts at (%d, %d)\n", x, y);

    for (int i = 0; i < 100; i++) {
        int move = rand() % 2;

        switch (direction) {
            case NORTH:
                if (move == 0) {
                    y++;
                } else {
                    direction = EAST;
                }
                break;
            case EAST:
                if (move == 0) {
                    x++;
                } else {
                    direction = SOUTH;
                }
                break;
            case SOUTH:
                if (move == 0) {
                    y--;
                } else {
                    direction = WEST;
                }
                break;
            case WEST:
                if (move == 0) {
                    x--;
                } else {
                    direction = NORTH;
                }
                break;
        }

        printf("The robot moves to (%d, %d)\n", x, y);
    }

    return 0;
}