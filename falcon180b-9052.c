//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
    double v;
    double w;
    int status;
} Robot;

void move(Robot* robot, double dt) {
    double v_mag = sqrt(robot->v * robot->v + robot->w * robot->w);
    robot->v += robot->w * dt;
    robot->w += (2 * PI * robot->v / v_mag) * dt;
    robot->x += robot->v * cos(robot->theta) * dt;
    robot->y += robot->v * sin(robot->theta) * dt;
}

void turn(Robot* robot, double dt, double turn_rate) {
    robot->theta += turn_rate * dt;
    if (robot->theta > 2 * PI) {
        robot->theta -= 2 * PI;
    } else if (robot->theta < 0) {
        robot->theta += 2 * PI;
    }
}

int main() {
    srand(time(NULL));
    Robot robot = {0, 0, 0, 0, 0, 0};

    robot.status = 1;

    while (robot.status == 1) {
        double dt = 0.1;
        double turn_rate = rand() % 101 - 50;

        move(&robot, dt);
        turn(&robot, dt, turn_rate);

        printf("Robot is at (%lf, %lf), facing %lf degrees\n", robot.x, robot.y, robot.theta * 180 / PI);
        usleep(100000);
    }

    return 0;
}