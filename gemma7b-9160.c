//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROBOTS 10

typedef struct Robot {
    int x;
    int y;
    int direction;
} Robot;

void moveRobot(Robot *r, int dx, int dy) {
    r->x += dx;
    r->y += dy;

    switch (r->direction) {
        case 0:
            r->x++;
            break;
        case 1:
            r->y++;
            break;
        case 2:
            r->x--;
            break;
        case 3:
            r->y--;
            break;
    }
}

int main() {
    Robot robots[MAX_ROBOTS];

    for (int i = 0; i < MAX_ROBOTS; i++) {
        robots[i].x = 0;
        robots[i].y = 0;
        robots[i].direction = 0;
    }

    moveRobot(&robots[0], 3, 2);
    moveRobot(&robots[1], -2, 1);
    moveRobot(&robots[2], 1, -1);

    for (int i = 0; i < MAX_ROBOTS; i++) {
        printf("Robot %d: x = %d, y = %d, direction = %d\n", i, robots[i].x, robots[i].y, robots[i].direction);
    }

    return 0;
}