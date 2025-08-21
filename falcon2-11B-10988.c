//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct robot {
    int x;
    int y;
    int angle;
    int speed;
    int maxSpeed;
} Robot;

Robot createRobot(int x, int y, int angle, int speed, int maxSpeed) {
    Robot r;
    r.x = x;
    r.y = y;
    r.angle = angle;
    r.speed = speed;
    r.maxSpeed = maxSpeed;
    return r;
}

void moveForward(Robot *r, int steps) {
    r->x += r->speed * cos(r->angle);
    r->y += r->speed * sin(r->angle);
    if (r->x > r->maxSpeed) {
        r->x = r->maxSpeed;
    }
    if (r->x < 0) {
        r->x = 0;
    }
    if (r->y > r->maxSpeed) {
        r->y = r->maxSpeed;
    }
    if (r->y < 0) {
        r->y = 0;
    }
}

void turnLeft(Robot *r, int steps) {
    r->angle -= M_PI / 2;
    if (r->angle < 0) {
        r->angle = M_PI;
    }
}

void turnRight(Robot *r, int steps) {
    r->angle += M_PI / 2;
    if (r->angle > 2 * M_PI) {
        r->angle = 0;
    }
}

void main() {
    srand(time(NULL));

    Robot robot = createRobot(0, 0, 0, 1, 10);

    int steps = 100;

    for (int i = 0; i < steps; i++) {
        int move = rand() % 3;

        switch (move) {
            case 0:
                moveForward(&robot, 1);
                break;
            case 1:
                turnLeft(&robot, 1);
                break;
            case 2:
                turnRight(&robot, 1);
                break;
        }
    }

    printf("Robot's final position: (%d, %d)\n", robot.x, robot.y);
}