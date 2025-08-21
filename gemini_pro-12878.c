//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 10
#define MAX_Y 10
#define MAX_Z 10

typedef struct {
    int x;
    int y;
    int z;
} Position;

typedef struct {
    Position position;
    int speed;
    int direction;
} Robot;

void initRobot(Robot *robot) {
    robot->position.x = 0;
    robot->position.y = 0;
    robot->position.z = 0;
    robot->speed = 1;
    robot->direction = 0;
}

void printRobot(Robot *robot) {
    printf("Robot position: (%d, %d, %d)\n", robot->position.x, robot->position.y, robot->position.z);
    printf("Robot speed: %d\n", robot->speed);
    printf("Robot direction: %d\n", robot->direction);
}

void moveRobot(Robot *robot) {
    switch (robot->direction) {
        case 0:
            robot->position.x += robot->speed;
            break;
        case 1:
            robot->position.y += robot->speed;
            break;
        case 2:
            robot->position.z += robot->speed;
            break;
        case 3:
            robot->position.x -= robot->speed;
            break;
        case 4:
            robot->position.y -= robot->speed;
            break;
        case 5:
            robot->position.z -= robot->speed;
            break;
    }

    if (robot->position.x < 0) {
        robot->position.x = 0;
    } else if (robot->position.x > MAX_X) {
        robot->position.x = MAX_X;
    }

    if (robot->position.y < 0) {
        robot->position.y = 0;
    } else if (robot->position.y > MAX_Y) {
        robot->position.y = MAX_Y;
    }

    if (robot->position.z < 0) {
        robot->position.z = 0;
    } else if (robot->position.z > MAX_Z) {
        robot->position.z = MAX_Z;
    }
}

int main() {
    Robot robot;

    initRobot(&robot);
    printRobot(&robot);

    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        robot.direction = rand() % 6;
        moveRobot(&robot);
        printRobot(&robot);
    }

    return 0;
}