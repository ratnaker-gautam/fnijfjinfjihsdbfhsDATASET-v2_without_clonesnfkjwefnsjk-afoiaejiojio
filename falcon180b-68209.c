//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct point2D {
    double x;
    double y;
};

struct robot {
    struct point2D position;
    double heading;
    double speed;
};

void initialize_robot(struct robot* robot) {
    robot->position.x = 0;
    robot->position.y = 0;
    robot->heading = 0;
    robot->speed = 0;
}

void move_robot(struct robot* robot, double distance, double angle) {
    double new_x = robot->position.x + distance * cos(angle + robot->heading);
    double new_y = robot->position.y + distance * sin(angle + robot->heading);

    robot->position.x = new_x;
    robot->position.y = new_y;
}

void turn_robot(struct robot* robot, double angle) {
    robot->heading += angle;
}

void set_speed(struct robot* robot, double speed) {
    robot->speed = speed;
}

void update_robot(struct robot* robot, double dt) {
    double distance = robot->speed * dt;

    move_robot(robot, distance, robot->heading);
}

int main() {
    struct robot my_robot;

    initialize_robot(&my_robot);

    set_speed(&my_robot, 1.0);

    update_robot(&my_robot, 1.0);

    printf("Position: (%lf, %lf)\n", my_robot.position.x, my_robot.position.y);
    printf("Heading: %lf\n", my_robot.heading);

    return 0;
}