//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point position;
    double angle;
    double speed;
    double acceleration;
} Robot;

void initialize_robot(Robot* robot) {
    robot->position.x = 0;
    robot->position.y = 0;
    robot->angle = 0;
    robot->speed = 0;
    robot->acceleration = 0;
}

void move_robot(Robot* robot, double distance, double angle) {
    double dx = distance * cos(angle);
    double dy = distance * sin(angle);
    double da = angle - robot->angle;
    double a = da / distance;
    robot->position.x += dx;
    robot->position.y += dy;
    robot->angle += a;
}

void turn_robot(Robot* robot, double angle) {
    robot->angle += angle;
}

void accelerate_robot(Robot* robot, double acceleration) {
    robot->acceleration = acceleration;
}

void decelerate_robot(Robot* robot, double deceleration) {
    robot->acceleration = -deceleration;
}

void update_robot(Robot* robot) {
    robot->speed += robot->acceleration;
    double x_offset = robot->speed * cos(robot->angle);
    double y_offset = robot->speed * sin(robot->angle);
    robot->position.x += x_offset;
    robot->position.y += y_offset;
}

int main() {
    Robot robot;
    initialize_robot(&robot);
    move_robot(&robot, 10, 90);
    turn_robot(&robot, 90);
    accelerate_robot(&robot, 5);
    decelerate_robot(&robot, 2);
    update_robot(&robot);
    printf("Robot position: (%lf, %lf)\n", robot.position.x, robot.position.y);
    return 0;
}