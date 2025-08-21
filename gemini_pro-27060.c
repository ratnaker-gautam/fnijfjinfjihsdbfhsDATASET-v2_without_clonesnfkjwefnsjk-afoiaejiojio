//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} Pose;

typedef struct {
    double v;
    double w;
} Twist;

void forward_kinematics(Pose *pose, Twist *twist, double dt) {
    pose->x += twist->v * cos(pose->theta) * dt;
    pose->y += twist->v * sin(pose->theta) * dt;
    pose->theta += twist->w * dt;
}

void inverse_kinematics(Twist *twist, Pose *pose, Pose *goal, double k_v, double k_w) {
    double dx = goal->x - pose->x;
    double dy = goal->y - pose->y;
    double dtheta = atan2(dy, dx) - pose->theta;

    twist->v = k_v * sqrt(dx*dx + dy*dy);
    twist->w = k_w * dtheta;
}

int main() {
    Pose pose = {0, 0, 0};
    Pose goal = {1, 1, 0};

    double k_v = 1;
    double k_w = 2;

    double dt = 0.01;

    while (fabs(pose.x - goal.x) > 0.01 || fabs(pose.y - goal.y) > 0.01) {
        Twist twist;
        inverse_kinematics(&twist, &pose, &goal, k_v, k_w);
        forward_kinematics(&pose, &twist, dt);

        printf("x: %f, y: %f, theta: %f\n", pose.x, pose.y, pose.theta);
    }

    return 0;
}