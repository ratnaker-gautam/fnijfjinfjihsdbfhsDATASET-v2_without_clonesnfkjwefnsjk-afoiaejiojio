//Code Llama-13B DATASET v1.0 Category: Robot movement control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define MAX_SPEED 100.0
#define MIN_SPEED 0.0
#define MAX_ANGLE 90.0
#define MIN_ANGLE -90.0
#define TIME_STEP 0.01

typedef struct {
  double x;
  double y;
  double theta;
} pose_t;

pose_t get_pose(void) {
  pose_t pose;
  pose.x = 0.0;
  pose.y = 0.0;
  pose.theta = 0.0;
  return pose;
}

void set_pose(pose_t pose) {
  printf("Setting pose to (%f, %f, %f)\n", pose.x, pose.y, pose.theta);
}

double get_speed(void) {
  return (double)rand() / RAND_MAX * (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
}

double get_angle(void) {
  return (double)rand() / RAND_MAX * (MAX_ANGLE - MIN_ANGLE) + MIN_ANGLE;
}

void move_robot(void) {
  pose_t pose = get_pose();
  double speed = get_speed();
  double angle = get_angle();
  double x = pose.x + speed * cos(angle);
  double y = pose.y + speed * sin(angle);
  double theta = pose.theta + angle;
  pose.x = x;
  pose.y = y;
  pose.theta = theta;
  set_pose(pose);
}

int main(void) {
  srand(time(NULL));
  while (1) {
    move_robot();
    usleep(TIME_STEP * 1000000);
  }
  return 0;
}