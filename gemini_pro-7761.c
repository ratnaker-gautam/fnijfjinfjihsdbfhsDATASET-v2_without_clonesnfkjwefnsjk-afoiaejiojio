//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define DEG2RAD(x) ((x) * PI / 180.0)
#define RAD2DEG(x) ((x) * 180.0 / PI)

typedef struct {
  double x;
  double y;
  double theta;
} pose_t;

typedef struct {
  double v;
  double w;
} twist_t;

void init_pose(pose_t *pose) {
  pose->x = 0.0;
  pose->y = 0.0;
  pose->theta = 0.0;
}

void update_pose(pose_t *pose, twist_t *twist, double dt) {
  pose->x += twist->v * cos(pose->theta) * dt;
  pose->y += twist->v * sin(pose->theta) * dt;
  pose->theta += twist->w * dt;
}

void print_pose(pose_t *pose) {
  printf("x: %f, y: %f, theta: %f\n", pose->x, pose->y, pose->theta);
}

int main() {
  srand(time(NULL));

  pose_t pose;
  init_pose(&pose);

  twist_t twist;
  twist.v = 0.1;
  twist.w = 0.0;

  double dt = 0.1;

  while (1) {
    update_pose(&pose, &twist, dt);
    print_pose(&pose);

    // Randomly change the direction of the robot
    if (rand() % 100 < 10) {
      twist.w = (rand() % 2) * 2 - 1;  // Randomly turn left or right
    }

    usleep(100000);  // Sleep for 100000 microseconds (0.1 seconds)
  }

  return 0;
}