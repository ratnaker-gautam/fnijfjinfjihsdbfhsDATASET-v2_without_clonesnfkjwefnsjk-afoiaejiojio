//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.1
#define WHEEL_BASE 0.3
#define MAX_SPEED 0.5
#define MAX_TURN_SPEED 1.5

#define FORWARD 0
#define BACKWARD 1
#define LEFT 2
#define RIGHT 3
#define STOP 4

struct Vector2D {
    double x;
    double y;
};

struct Robot {
    double x;
    double y;
    double theta;
    double v;
    double w;
};

void move(struct Robot* robot, int direction, double speed) {
    switch (direction) {
        case FORWARD:
            robot->v = speed * cos(robot->theta);
            robot->w = speed * sin(robot->theta);
            break;
        case BACKWARD:
            robot->v = -speed * cos(robot->theta);
            robot->w = -speed * sin(robot->theta);
            break;
        case LEFT:
            robot->v = -speed * sin(robot->theta - PI / 2);
            robot->w = speed * cos(robot->theta - PI / 2);
            break;
        case RIGHT:
            robot->v = speed * sin(robot->theta + PI / 2);
            robot->w = -speed * cos(robot->theta + PI / 2);
            break;
        case STOP:
            robot->v = 0;
            robot->w = 0;
            break;
        default:
            break;
    }
}

void turn(struct Robot* robot, int direction, double speed) {
    switch (direction) {
        case LEFT:
            robot->w = speed;
            break;
        case RIGHT:
            robot->w = -speed;
            break;
        default:
            break;
    }
}

void update(struct Robot* robot, double dt) {
    robot->x += robot->v * cos(robot->theta) * dt;
    robot->y += robot->v * sin(robot->theta) * dt;
    robot->theta += robot->w * dt;
}

int main() {
    struct Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;
    robot.v = 0;
    robot.w = 0;

    printf("Welcome to the Robot Movement Control Program!\n");
    printf("Use the arrow keys to move the robot.\n");
    printf("Press's' to stop the robot.\n");
    printf("Press 'q' to quit the program.\n");

    while (1) {
        char key = getchar();
        if (key == 'w' || key == 'W') {
            move(&robot, FORWARD, MAX_SPEED);
        } else if (key =='s' || key == 'S') {
            move(&robot, BACKWARD, MAX_SPEED);
        } else if (key == 'a' || key == 'A') {
            turn(&robot, LEFT, MAX_TURN_SPEED);
        } else if (key == 'd' || key == 'D') {
            turn(&robot, RIGHT, MAX_TURN_SPEED);
        } else if (key =='s' || key == 'S') {
            move(&robot, STOP, 0);
        } else if (key == 'q' || key == 'Q') {
            break;
        }

        update(&robot, 0.1);

        printf("Current position: (%lf, %lf)\n", robot.x, robot.y);
        printf("Current speed: %lf m/s\n", robot.v);
        printf("Current turn speed: %lf rad/s\n", robot.w);
        printf("\n");
    }

    return 0;
}