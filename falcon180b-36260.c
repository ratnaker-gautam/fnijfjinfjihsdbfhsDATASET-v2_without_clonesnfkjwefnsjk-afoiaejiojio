//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define ROBOT_RADIUS 0.15
#define ROBOT_WHEEL_RADIUS 0.03
#define ROBOT_WHEEL_DISTANCE 0.25
#define ROBOT_MAX_SPEED 0.5
#define ROBOT_MAX_TURN_SPEED 2 * PI

typedef struct {
    double x;
    double y;
    double theta;
} Robot;

void robot_init(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

void robot_move(Robot* robot, double v, double w) {
    double delta_x = v * cos(robot->theta);
    double delta_y = v * sin(robot->theta);
    double delta_theta = w;

    robot->x += delta_x;
    robot->y += delta_y;
    robot->theta += delta_theta;
}

void robot_turn(Robot* robot, double w) {
    double delta_theta = w;

    robot->theta += delta_theta;
}

void robot_print(Robot* robot) {
    printf("Robot position: (%.2f, %.2f), orientation: %.2f\n", robot->x, robot->y, robot->theta * 180 / PI);
}

int main() {
    Robot robot;
    robot_init(&robot);

    double v = 0.2;
    double w = 0.1;

    while (1) {
        robot_move(&robot, v, w);
        robot_print(&robot);
        usleep(100000);
    }

    return 0;
}