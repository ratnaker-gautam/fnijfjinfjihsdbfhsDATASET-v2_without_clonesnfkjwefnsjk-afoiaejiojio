//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

int main() {

    int x = 0;
    int y = 0;
    int direction = 0;
    int steps = 0;

    while (1) {

        if (direction == 0) {
            x++;
            steps++;

            if (x == 10) {
                direction = 1;
            }
        }

        if (direction == 1) {
            y++;
            steps++;

            if (y == 10) {
                direction = 2;
            }
        }

        if (direction == 2) {
            x--;
            steps++;

            if (x == 0) {
                direction = 3;
            }
        }

        if (direction == 3) {
            y--;
            steps++;

            if (y == 0) {
                direction = 0;
            }
        }

        printf("Robot is at (%d, %d)\n", x, y);
        printf("Steps taken: %d\n", steps);

    }

    return 0;
}