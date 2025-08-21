//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROBOTS 10

typedef struct Robot {
    int x;
    int y;
    int direction;
    int speed;
} Robot;

void move_robot(Robot *robot) {
    switch (robot->direction) {
        case 0:
            robot->x++;
            break;
        case 1:
            robot->y++;
            break;
        case 2:
            robot->x--;
            break;
        case 3:
            robot->y--;
            break;
    }

    robot->speed++;
    if (robot->speed > 5) {
        robot->speed = 5;
    }
}

int main() {
    Robot robots[MAX_ROBOTS];
    int i;

    for (i = 0; i < MAX_ROBOTS; i++) {
        robots[i].x = 0;
        robots[i].y = 0;
        robots[i].direction = 0;
        robots[i].speed = 0;
    }

    srand(time(NULL));

    for (i = 0; i < MAX_ROBOTS; i++) {
        move_robot(&robots[i]);
    }

    return 0;
}