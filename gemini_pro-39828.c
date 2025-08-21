//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double theta;
} Pose;

typedef struct {
    double v;
    double w;
} Twist;

Twist compute_twist(Pose pose, Pose goal) {
    Twist twist;

    double dx = goal.x - pose.x;
    double dy = goal.y - pose.y;
    double dtheta = atan2(dy, dx) - pose.theta;

    double v = sqrt(dx * dx + dy * dy) / 5.0;
    double w = dtheta / 5.0;

    twist.v = v;
    twist.w = w;

    return twist;
}

void move_robot(Twist twist) {
    // Send the twist to the robot's motor controllers
}

int main() {
    // Define the start and goal poses
    Pose start = {0.0, 0.0, 0.0};
    Pose goal = {10.0, 10.0, 0.0};

    // Compute the twist
    Twist twist = compute_twist(start, goal);

    // Move the robot
    move_robot(twist);

    // Print the final pose
    printf("Final pose: (%.2f, %.2f, %.2f)\n", start.x, start.y, start.theta);

    return 0;
}