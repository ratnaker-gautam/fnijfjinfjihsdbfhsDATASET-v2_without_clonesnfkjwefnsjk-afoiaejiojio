//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define LEFT 1
#define RIGHT 2
#define UP 3
#define DOWN 4
#define STOP 5

int main() {
    int direction = STOP;
    int x, y, speed;
    int x_change, y_change;

    srand(time(NULL));

    while (1) {
        if (direction == STOP) {
            printf("Robot is stationary.\n");
            sleep(1);
            continue;
        }

        switch (direction) {
            case LEFT:
                x_change = -1;
                y_change = 0;
                break;
            case RIGHT:
                x_change = 1;
                y_change = 0;
                break;
            case UP:
                x_change = 0;
                y_change = -1;
                break;
            case DOWN:
                x_change = 0;
                y_change = 1;
                break;
        }

        x = x + x_change;
        y = y + y_change;

        printf("Robot is moving %d pixels to the %s and %d pixels to the %s with speed %d.\n",
               x_change, (x_change > 0)? "right" : "left",
               y_change, (y_change > 0)? "up" : "down", speed);
        sleep(1);

        speed = speed + 1;

        if (speed > 10) {
            direction = STOP;
            speed = 0;
        }
    }

    return 0;
}