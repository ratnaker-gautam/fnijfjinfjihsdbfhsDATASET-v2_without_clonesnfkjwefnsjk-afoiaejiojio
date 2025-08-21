//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} Robot;

void move(Robot *robot, double distance, double direction) {
    double d = distance * cos(direction);
    double r = distance * sin(direction);
    robot->x += d;
    robot->y += r;
    robot->theta += direction;
}

void turn(Robot *robot, double angle) {
    robot->theta += angle;
}

void main() {
    Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.theta = 0;

    move(&robot, 10, 0);
    printf("Position: (%.2f, %.2f)\n", robot.x, robot.y);

    turn(&robot, PI / 2);
    printf("Heading: %.2f\n", robot.theta);

    move(&robot, 10, 0);
    printf("Position: (%.2f, %.2f)\n", robot.x, robot.y);

    turn(&robot, -PI / 2);
    printf("Heading: %.2f\n", robot.theta);

    move(&robot, 10, 0);
    printf("Position: (%.2f, %.2f)\n", robot.x, robot.y);

    turn(&robot, PI / 2);
    printf("Heading: %.2f\n", robot.theta);

    move(&robot, 10, 0);
    printf("Position: (%.2f, %.2f)\n", robot.x, robot.y);

    turn(&robot, -PI / 2);
    printf("Heading: %.2f\n", robot.theta);

    move(&robot, 10, 0);
    printf("Position: (%.2f, %.2f)\n", robot.x, robot.y);

    turn(&robot, PI / 2);
    printf("Heading: %.2f\n", robot.theta);

    move(&robot, 10, 0);
    printf("Position: (%.2f, %.2f)\n", robot.x, robot.y);

    turn(&robot, -PI / 2);
    printf("Heading: %.2f\n", robot.theta);

    move(&robot, 10, 0);
    printf("Position: (%.2f, %.2f)\n", robot.x, robot.y);

    turn(&robot, PI / 2);
    printf("Heading: %.2f\n", robot.theta);
}