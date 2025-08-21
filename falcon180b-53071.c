//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define PI 3.14159265358979323846
#define WHEEL_DIAMETER 0.075
#define TICKS_PER_REVOLUTION 1440
#define WHEEL_CIRCUMFERENCE (2 * PI * WHEEL_DIAMETER)
#define MM_PER_TICK (WHEEL_CIRCUMFERENCE / TICKS_PER_REVOLUTION)

struct robot_position {
    double x;
    double y;
    double theta;
};

void *move_robot(void *arg) {
    struct robot_position *position = arg;
    double target_x = position->x + 0.1;
    double target_y = position->y + 0.1;
    double target_theta = position->theta + 0.1;

    double dx = target_x - position->x;
    double dy = target_y - position->y;
    double dtheta = target_theta - position->theta;

    double v = 0.1;
    double w = v / WHEEL_CIRCUMFERENCE;

    double t = sqrt(dx * dx + dy * dy) / v;
    double dt = 0.01;

    for (double i = 0; i <= t; i += dt) {
        double x = position->x + dx * i / t;
        double y = position->y + dy * i / t;
        double theta = position->theta + dtheta * i / t;

        double left_speed = v + w * (x - position->x);
        double right_speed = v - w * (x - position->x);

        printf("%.2f %.2f %.2f\n", left_speed, right_speed, theta);
        usleep(100000);
    }

    position->x = target_x;
    position->y = target_y;
    position->theta = target_theta;
}

int main() {
    pthread_t thread_id;
    struct robot_position position = {0, 0, 0};

    pthread_create(&thread_id, NULL, move_robot, &position);

    while (1) {
        usleep(100000);
    }

    return 0;
}