//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define ROBOT_SPEED 10

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point position;
    double heading;
} Robot;

void move(Robot* robot, double distance) {
    double dx = distance * cos(robot->heading);
    double dy = distance * sin(robot->heading);
    robot->position.x += dx;
    robot->position.y += dy;
}

void turn(Robot* robot, double angle) {
    robot->heading += angle;
}

void move_to(Robot* robot, Point destination) {
    double dx = destination.x - robot->position.x;
    double dy = destination.y - robot->position.y;
    double angle = atan2(dy, dx);
    move(robot, sqrt(dx*dx + dy*dy));
    turn(robot, angle - robot->heading);
}

int main() {
    srand(time(NULL));

    Robot robot;
    robot.position.x = rand() % 100;
    robot.position.y = rand() % 100;
    robot.heading = rand() % 360;

    Point destination;
    destination.x = rand() % 100;
    destination.y = rand() % 100;

    int steps = 0;
    while (steps < 1000) {
        move(&robot, ROBOT_SPEED);
        steps++;
        if (abs(robot.position.x - destination.x) < 10 && abs(robot.position.y - destination.y) < 10) {
            break;
        }
    }

    return 0;
}