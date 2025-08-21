//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} robot_t;

void robot_init(robot_t* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

void robot_move(robot_t* robot, double dx, double dy, double dtheta) {
    robot->x += dx;
    robot->y += dy;
    robot->theta += dtheta;
}

void robot_turn(robot_t* robot, double dtheta) {
    robot->theta += dtheta;
}

void robot_print(robot_t* robot) {
    printf("(%.2f, %.2f, %.2f)\n", robot->x, robot->y, robot->theta);
}

int main() {
    srand(time(NULL));

    robot_t robot;
    robot_init(&robot);

    int num_steps = 1000;
    double step_size = 0.1;

    for (int i = 0; i < num_steps; i++) {
        // Move forward
        robot_move(&robot, step_size, 0, 0);

        // Turn left
        robot_turn(&robot, PI / 4);

        // Move forward
        robot_move(&robot, step_size, 0, 0);

        // Turn right
        robot_turn(&robot, -PI / 4);
    }

    robot_print(&robot);

    return 0;
}