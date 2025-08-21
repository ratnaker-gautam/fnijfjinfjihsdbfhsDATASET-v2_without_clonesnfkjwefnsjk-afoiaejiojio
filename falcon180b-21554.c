//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Point3D;

typedef struct {
    double pitch, yaw, roll;
} Orientation;

typedef struct {
    Point3D position;
    Orientation orientation;
} Robot;

void robot_init(Robot *robot) {
    robot->position.x = 0;
    robot->position.y = 0;
    robot->position.z = 0;
    robot->orientation.pitch = 0;
    robot->orientation.yaw = 0;
    robot->orientation.roll = 0;
}

void robot_move(Robot *robot, double distance) {
    double dx = cos(robot->orientation.yaw) * distance;
    double dy = sin(robot->orientation.yaw) * distance;
    robot->position.x += dx;
    robot->position.y += dy;
}

void robot_turn(Robot *robot, double angle) {
    robot->orientation.yaw += angle;
}

void robot_pitch(Robot *robot, double angle) {
    robot->orientation.pitch += angle;
}

void robot_roll(Robot *robot, double angle) {
    robot->orientation.roll += angle;
}

void robot_print(Robot *robot) {
    printf("Position: (%lf, %lf, %lf)\n", robot->position.x, robot->position.y, robot->position.z);
    printf("Orientation: (%lf, %lf, %lf)\n", robot->orientation.pitch, robot->orientation.yaw, robot->orientation.roll);
}

int main() {
    Robot robot;
    robot_init(&robot);

    robot_move(&robot, 1.0);
    robot_turn(&robot, PI / 4);
    robot_pitch(&robot, PI / 6);
    robot_roll(&robot, PI / 8);

    robot_print(&robot);

    return 0;
}