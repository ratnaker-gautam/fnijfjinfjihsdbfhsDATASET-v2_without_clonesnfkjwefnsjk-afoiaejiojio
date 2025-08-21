//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_BASE 0.25
#define WHEEL_RADIUS 0.05
#define ENC_TICKS_PER_REV 1000
#define GEAR_RATIO 1.0
#define MAX_SPEED 0.5
#define MAX_ANGULAR_SPEED 2.0 * PI

typedef struct {
    double x, y, theta;
} Vector;

typedef struct {
    double left, right;
} WheelSpeeds;

void set_wheel_speeds(WheelSpeeds *speeds, double linear_speed, double angular_speed) {
    double left = linear_speed - angular_speed * WHEEL_BASE / 2.0;
    double right = linear_speed + angular_speed * WHEEL_BASE / 2.0;

    if (left < 0.0) {
        left = 0.0;
        right = linear_speed;
    } else if (right < 0.0) {
        right = 0.0;
        left = linear_speed;
    }

    speeds->left = left / (2.0 * PI * WHEEL_RADIUS * GEAR_RATIO);
    speeds->right = right / (2.0 * PI * WHEEL_RADIUS * GEAR_RATIO);
}

void update_odometry(Vector *pose, WheelSpeeds speeds, double dt) {
    double v = speeds.left + speeds.right;
    double w = (speeds.left - speeds.right) / WHEEL_BASE;

    pose->x += v * cos(pose->theta) * dt;
    pose->y += v * sin(pose->theta) * dt;
    pose->theta += w * dt;
}

int main() {
    Vector pose = {0.0, 0.0, 0.0};
    WheelSpeeds speeds = {0.0, 0.0};

    for (int i = 0; i < 100; ++i) {
        double target_speed = i / 100.0 * MAX_SPEED;
        double target_angular_speed = i / 100.0 * MAX_ANGULAR_SPEED;

        set_wheel_speeds(&speeds, target_speed, target_angular_speed);
        update_odometry(&pose, speeds, 0.01);

        printf("%.2f %.2f %.2f\n", pose.x, pose.y, pose.theta);
    }

    return 0;
}