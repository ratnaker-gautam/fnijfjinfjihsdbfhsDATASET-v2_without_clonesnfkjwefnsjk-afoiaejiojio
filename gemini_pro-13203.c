//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: rigorous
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
} Motion;

Pose update_pose(Pose pose, Motion motion, double dt) {
    pose.x += motion.v * dt * cos(pose.theta);
    pose.y += motion.v * dt * sin(pose.theta);
    pose.theta += motion.w * dt;

    return pose;
}

Motion calculate_motion(Pose pose, Pose goal, double v_max, double w_max) {
    double dx = goal.x - pose.x;
    double dy = goal.y - pose.y;
    double dtheta = atan2(dy, dx) - pose.theta;

    if (dtheta > PI) {
        dtheta -= 2 * PI;
    } else if (dtheta < -PI) {
        dtheta += 2 * PI;
    }

    double v = v_max;
    double w = w_max;

    if (fabs(dtheta) > PI / 2) {
        v = 0;
    } else if (fabs(dtheta) > PI / 4) {
        v = v_max / 2;
    }

    if (fabs(dtheta) > PI / 8) {
        w = w_max / 2;
    }

    return (Motion) {v, w};
}

int main() {
    Pose pose = {0, 0, 0};
    Pose goal = {10, 10, 0};

    double v_max = 1.0;
    double w_max = 1.0;
    double dt = 0.1;

    while (fabs(pose.x - goal.x) > 0.1 || fabs(pose.y - goal.y) > 0.1) {
        Motion motion = calculate_motion(pose, goal, v_max, w_max);
        pose = update_pose(pose, motion, dt);

        printf("Pose: (%.2f, %.2f, %.2f)\n", pose.x, pose.y, pose.theta * 180 / PI);
        printf("Motion: (%.2f, %.2f)\n\n", motion.v, motion.w);
    }

    return 0;
}