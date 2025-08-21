//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point pos;
  int dir;  // 0 = up, 1 = right, 2 = down, 3 = left
} Robot;

void move_robot(Robot *robot) {
  switch (robot->dir) {
    case 0:
      robot->pos.y--;
      break;
    case 1:
      robot->pos.x++;
      break;
    case 2:
      robot->pos.y++;
      break;
    case 3:
      robot->pos.x--;
      break;
  }
}

void turn_robot(Robot *robot) {
  robot->dir = (robot->dir + 1) % 4;
}

int main() {
  srand(time(NULL));

  Robot robot;
  robot.pos.x = rand() % MAX_X;
  robot.pos.y = rand() % MAX_Y;
  robot.dir = rand() % 4;

  for (int i = 0; i < 100; i++) {
    int action = rand() % 2;

    if (action == 0) {
      move_robot(&robot);
    } else {
      turn_robot(&robot);
    }

    printf("The robot is now at (%d, %d) and facing %d.\n", robot.pos.x, robot.pos.y, robot.dir);
  }

  return 0;
}