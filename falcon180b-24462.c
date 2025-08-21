//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} robot_t;

robot_t robot;

void update_robot_position(double v, double w) {
    double dt = 0.01;
    double dx = v * cos(robot.theta) * dt;
    double dy = v * sin(robot.theta) * dt;
    double dtheta = w * dt;

    robot.x += dx;
    robot.y += dy;
    robot.theta += dtheta;
}

void move_robot(void *arg) {
    double v = 0.1;
    double w = 0.0;

    while (1) {
        update_robot_position(v, w);
        printf("Robot position: (%lf, %lf, %lf)\n", robot.x, robot.y, robot.theta);
        sleep(1);
    }
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, move_robot, NULL);

    while (1) {
        double v = 0.2;
        double w = 0.5;

        update_robot_position(v, w);
        printf("Robot position: (%lf, %lf, %lf)\n", robot.x, robot.y, robot.theta);
        sleep(1);
    }

    return 0;
}