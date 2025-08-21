//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: complex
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
} Velocity;

Pose pose;
Velocity velocity;

void update_pose(Velocity v, double dt) {
  pose.x += v.v * cos(pose.theta) * dt;
  pose.y += v.v * sin(pose.theta) * dt;
  pose.theta += v.w * dt;
}

void set_velocity(double v, double w) {
  velocity.v = v;
  velocity.w = w;
}

void move_to_goal(Pose goal, double v, double w, double dt) {
  double dx = goal.x - pose.x;
  double dy = goal.y - pose.y;
  double dtheta = atan2(dy, dx) - pose.theta;

  if (fabs(dtheta) > PI) {
    dtheta -= 2 * PI;
  }

  if (fabs(dtheta) < PI) {
    set_velocity(v, w * dtheta);
  } else {
    set_velocity(-v, w * dtheta);
  }

  update_pose(velocity, dt);
}

int main() {
  Pose goal = {1.0, 0.0, 0.0};
  double v = 0.5;
  double w = 0.2;
  double dt = 0.1;

  while (fabs(pose.x - goal.x) > 0.01 || fabs(pose.y - goal.y) > 0.01) {
    move_to_goal(goal, v, w, dt);
    printf("Current pose: (%.2f, %.2f, %.2f)\n", pose.x, pose.y, pose.theta);
  }

  return 0;
}