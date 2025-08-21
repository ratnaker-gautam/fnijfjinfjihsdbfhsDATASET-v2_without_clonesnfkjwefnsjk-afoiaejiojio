//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.05
#define WHEEL_BASE 0.25

#define FORWARD 0
#define BACKWARD 1
#define TURN_LEFT 2
#define TURN_RIGHT 3
#define STOP 4

typedef struct {
    double x, y;
} Vector;

typedef struct {
    double theta;
    Vector position;
} Robot;

void init_robot(Robot* robot) {
    robot->theta = 0;
    robot->position.x = 0;
    robot->position.y = 0;
}

void move_robot(Robot* robot, int direction, double distance) {
    switch (direction) {
        case FORWARD:
            robot->position.x += cos(robot->theta) * distance;
            robot->position.y += sin(robot->theta) * distance;
            break;
        case BACKWARD:
            robot->position.x -= cos(robot->theta) * distance;
            robot->position.y -= sin(robot->theta) * distance;
            break;
        case TURN_LEFT:
            robot->theta -= distance * WHEEL_RADIUS / WHEEL_BASE;
            break;
        case TURN_RIGHT:
            robot->theta += distance * WHEEL_RADIUS / WHEEL_BASE;
            break;
        case STOP:
            break;
        default:
            printf("Invalid direction: %d\n", direction);
            exit(1);
    }
}

void print_robot(Robot* robot) {
    printf("Robot position: (%.2f, %.2f), theta: %.2f\n", robot->position.x, robot->position.y, robot->theta);
}

int main() {
    srand(time(NULL));

    Robot robot;
    init_robot(&robot);

    int direction = FORWARD;
    double distance = 0.1;

    while (1) {
        move_robot(&robot, direction, distance);
        print_robot(&robot);

        direction = rand() % 5;
        distance = (double)rand() / RAND_MAX * 0.2;

        usleep(100000);
    }

    return 0;
}