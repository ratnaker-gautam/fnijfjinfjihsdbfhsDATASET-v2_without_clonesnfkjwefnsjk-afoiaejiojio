//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Vector2D {
    double x;
    double y;
};

struct Robot {
    struct Vector2D position;
    double heading;
    double speed;
};

void move(struct Robot* robot, double distance, double angle) {
    double new_x = robot->position.x + distance * cos(robot->heading + angle * PI / 180);
    double new_y = robot->position.y + distance * sin(robot->heading + angle * PI / 180);

    robot->position.x = new_x;
    robot->position.y = new_y;
}

void turn(struct Robot* robot, double angle) {
    robot->heading += angle * PI / 180;
}

int main() {
    struct Robot robot;

    robot.position.x = 0;
    robot.position.y = 0;
    robot.heading = 0;
    robot.speed = 0;

    printf("Robot initialized at position (%lf, %lf)\n", robot.position.x, robot.position.y);

    move(&robot, 2, 90);
    printf("Moved 2 meters at 90 degrees, now at position (%lf, %lf)\n", robot.position.x, robot.position.y);

    turn(&robot, 45);
    printf("Turned 45 degrees, now facing %lf degrees\n", robot.heading * 180 / PI);

    move(&robot, 3, 0);
    printf("Moved 3 meters forward, now at position (%lf, %lf)\n", robot.position.x, robot.position.y);

    turn(&robot, -90);
    printf("Turned 90 degrees counter-clockwise, now facing %lf degrees\n", robot.heading * 180 / PI);

    move(&robot, 2, 180);
    printf("Moved 2 meters backward, now at position (%lf, %lf)\n", robot.position.x, robot.position.y);

    return 0;
}