//MISTRAL-7B DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>

#define PI 3.14159265358979323846
#define LEFT 1
#define RIGHT 0
#define FORWARD 1
#define BACKWARD 0
#define STOP 0

struct point {
    float x;
    float y;
};

struct robot {
    int direction;
    float speed;
    struct point position;
};

void turn(struct robot *robot, int direction) {
    float angle = 90.0;
    if (direction == LEFT) angle = -angle;

    float radians = angle * PI / 180.0;

    float sinValue = sin(radians);
    float cosValue = cos(radians);

    float newX = robot->position.x * cosValue - robot->position.y * sinValue;
    float newY = robot->position.x * sinValue + robot->position.y * cosValue;

    robot->position.x = newX;
    robot->position.y = newY;
}

void move(struct robot *robot, int direction, float distance) {
    if (direction == FORWARD) {
        robot->position.x += distance * cos(robot->direction * PI / 180.0);
        robot->position.y += distance * sin(robot->direction * PI / 180.0);
    } else if (direction == BACKWARD) {
        robot->position.x -= distance * cos(robot->direction * PI / 180.0);
        robot->position.y -= distance * sin(robot->direction * PI / 180.0);
    }
}

int main() {
    struct robot robot;
    robot.direction = STOP;
    robot.speed = 1.0;
    robot.position.x = 0.0;
    robot.position.y = 0.0;

    int randDirection;
    float randDistance;

    while (1) {
        randDirection = rand() % 2;
        randDistance = (float)rand() / RAND_MAX * 10.0;

        printf("Current position: (%f, %f)\n", robot.position.x, robot.position.y);

        if (randDirection) {
            turn(&robot, RIGHT);
        } else {
            turn(&robot, LEFT);
        }

        move(&robot, randDirection ? RIGHT : LEFT, randDistance * robot.speed);

        sleep(1);
    }

    return 0;
}