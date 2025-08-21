//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROBOT_SPEED 100
#define ROBOT_WIDTH 200
#define ROBOT_HEIGHT 200

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct Robot {
    int x;
    int y;
    enum Direction direction;
};

void moveRobot(struct Robot* robot, enum Direction direction) {
    switch (direction) {
        case UP:
            robot->y -= ROBOT_SPEED;
            break;
        case DOWN:
            robot->y += ROBOT_SPEED;
            break;
        case LEFT:
            robot->x -= ROBOT_SPEED;
            break;
        case RIGHT:
            robot->x += ROBOT_SPEED;
            break;
    }
}

bool checkCollision(struct Robot* robot, int width, int height) {
    if (robot->x < 0 || robot->x >= width) {
        return true;
    }
    if (robot->y < 0 || robot->y >= height) {
        return true;
    }
    return false;
}

int main() {
    struct Robot robot = {0, 0, UP};
    int width = ROBOT_WIDTH;
    int height = ROBOT_HEIGHT;

    while (true) {
        system("clear");
        printf("Robot Movement Control\n");
        printf("Press W to move up\n");
        printf("Press S to move down\n");
        printf("Press A to move left\n");
        printf("Press D to move right\n");
        printf("Press Q to quit\n");

        char input = getchar();

        if (input == 'w' || input == 'W') {
            moveRobot(&robot, UP);
        } else if (input =='s' || input == 'S') {
            moveRobot(&robot, DOWN);
        } else if (input == 'a' || input == 'A') {
            moveRobot(&robot, LEFT);
        } else if (input == 'd' || input == 'D') {
            moveRobot(&robot, RIGHT);
        } else if (input == 'q' || input == 'Q') {
            break;
        }

        if (checkCollision(&robot, width, height)) {
            printf("Robot collided with the wall!\n");
            break;
        }

        robot.x = robot.x % width;
        robot.y = robot.y % height;

        printf("Robot position: (%d, %d)\n", robot.x, robot.y);
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}