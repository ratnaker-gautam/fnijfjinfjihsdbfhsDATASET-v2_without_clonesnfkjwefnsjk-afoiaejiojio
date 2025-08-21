//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.1
#define WHEEL_BASE 0.3
#define BODY_WIDTH 0.2
#define BODY_LENGTH 0.4
#define MAX_SPEED 1.0
#define MAX_TORQUE 5.0

typedef struct {
    double x, y, theta;
} Pose;

typedef struct {
    double v, w;
} Twist;

Pose pose;
Twist twist;

void updatePose(double v, double w) {
    twist.v = v;
    twist.w = w;
    pose.x += twist.v * cos(pose.theta);
    pose.y += twist.v * sin(pose.theta);
    pose.theta += twist.w;
}

void limitSpeed(double *speed) {
    if (*speed > MAX_SPEED) {
        *speed = MAX_SPEED;
    } else if (*speed < -MAX_SPEED) {
        *speed = -MAX_SPEED;
    }
}

void limitTorque(double *torque) {
    if (*torque > MAX_TORQUE) {
        *torque = MAX_TORQUE;
    } else if (*torque < -MAX_TORQUE) {
        *torque = -MAX_TORQUE;
    }
}

void move(double speed, double torque) {
    double left_speed = speed - torque * WHEEL_RADIUS / WHEEL_BASE;
    double right_speed = speed + torque * WHEEL_RADIUS / WHEEL_BASE;
    limitSpeed(&left_speed);
    limitSpeed(&right_speed);
    limitTorque(&torque);
    updatePose(left_speed / WHEEL_RADIUS, (right_speed - left_speed) / WHEEL_BASE);
}

void turn(double speed) {
    double left_speed = speed;
    double right_speed = -speed;
    limitSpeed(&left_speed);
    limitSpeed(&right_speed);
    updatePose(0.0, (right_speed - left_speed) / WHEEL_BASE);
}

int main() {
    pose.x = 0.0;
    pose.y = 0.0;
    pose.theta = 0.0;
    twist.v = 0.0;
    twist.w = 0.0;

    move(0.5, 0.0);
    move(0.5, 0.5);
    turn(0.5);
    move(0.5, -0.5);
    turn(0.5);

    printf("Final pose (x, y, theta): (%lf, %lf, %lf)\n", pose.x, pose.y, pose.theta);

    return 0;
}