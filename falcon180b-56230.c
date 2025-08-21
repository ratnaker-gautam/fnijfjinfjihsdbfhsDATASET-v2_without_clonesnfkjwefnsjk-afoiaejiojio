//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Point {
    double x;
    double y;
};

struct Vector {
    double dx;
    double dy;
};

struct Robot {
    struct Point location;
    double heading;
    double speed;
};

void move(struct Robot* robot, double distance) {
    struct Vector vector = {cos(robot->heading), sin(robot->heading)};
    robot->location.x += vector.dx * distance;
    robot->location.y += vector.dy * distance;
}

void turn(struct Robot* robot, double angle) {
    robot->heading += angle;
    while (robot->heading < 0) {
        robot->heading += 2 * PI;
    }
    while (robot->heading >= 2 * PI) {
        robot->heading -= 2 * PI;
    }
}

int main() {
    struct Robot robot = {
       .location = {0, 0},
       .heading = 0,
       .speed = 1
    };

    move(&robot, 5);
    printf("Location: (%lf, %lf)\n", robot.location.x, robot.location.y);

    turn(&robot, PI / 4);
    move(&robot, 5);
    printf("Location: (%lf, %lf)\n", robot.location.x, robot.location.y);

    turn(&robot, -PI / 4);
    move(&robot, 5);
    printf("Location: (%lf, %lf)\n", robot.location.x, robot.location.y);

    turn(&robot, PI / 2);
    move(&robot, 5);
    printf("Location: (%lf, %lf)\n", robot.location.x, robot.location.y);

    turn(&robot, -PI / 2);
    move(&robot, 5);
    printf("Location: (%lf, %lf)\n", robot.location.x, robot.location.y);

    return 0;
}