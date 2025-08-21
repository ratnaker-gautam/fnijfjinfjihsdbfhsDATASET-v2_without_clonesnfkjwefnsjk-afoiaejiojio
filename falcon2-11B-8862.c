//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOVEMENTS 10

typedef struct {
    int x;
    int y;
    int direction;
    int speed;
} Robot;

void move_robot(Robot *robot) {
    int i;
    for (i = 0; i < robot->speed; i++) {
        switch (robot->direction) {
            case 0:
                robot->x++;
                robot->y = 0;
                break;
            case 1:
                robot->x--;
                robot->y = 0;
                break;
            case 2:
                robot->y++;
                robot->x = 0;
                break;
            case 3:
                robot->y--;
                robot->x = 0;
                break;
        }
    }
}

int main() {
    Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.direction = 0;
    robot.speed = 10;

    for (int i = 0; i < MAX_MOVEMENTS; i++) {
        printf("Movement %d\n", i+1);
        move_robot(&robot);
        printf("X: %d, Y: %d\n", robot.x, robot.y);
        sleep(1);
    }
    return 0;
}