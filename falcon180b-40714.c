//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define WHEEL_BASE 0.25
#define WHEEL_RADIUS 0.05
#define ENC_TICKS_PER_REV 1000
#define ENC_TICKS_PER_MM (ENC_TICKS_PER_REV / WHEEL_RADIUS)
#define MAX_SPEED 200
#define MAX_ACCELERATION 50
#define MAX_TURN_RATE 100

typedef struct {
    double x;
    double y;
    double theta;
} Pose;

typedef struct {
    double v;
    double omega;
} Twist;

void set_wheel_speeds(double v, double omega) {
    double left_speed = v - omega * WHEEL_BASE / 2;
    double right_speed = v + omega * WHEEL_BASE / 2;
    printf("Setting wheel speeds to (%g, %g)\n", left_speed, right_speed);
}

void go_to_pose(Pose target_pose, Pose current_pose) {
    double dx = target_pose.x - current_pose.x;
    double dy = target_pose.y - current_pose.y;
    double dtheta = target_pose.theta - current_pose.theta;

    double v = sqrt(MAX_SPEED * MAX_SPEED - pow(MAX_ACCELERATION * MAX_TURN_RATE, 2));
    double omega = MAX_TURN_RATE * sqrt(pow(MAX_SPEED, 2) + pow(MAX_ACCELERATION * MAX_TURN_RATE, 2)) / MAX_SPEED;

    double t = sqrt(pow(v, 2) + pow(omega, 2)) * sqrt(pow(dx, 2) + pow(dy, 2)) / (v + omega * sin(dtheta) / WHEEL_BASE);

    printf("Traveling to pose (%g, %g, %g) for %g seconds\n", target_pose.x, target_pose.y, target_pose.theta, t);
}

int main() {
    srand(time(NULL));

    Pose current_pose = {0, 0, 0};
    Pose target_pose = {1, 1, 0};

    go_to_pose(target_pose, current_pose);

    return 0;
}