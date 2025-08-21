//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100

typedef struct {
  int x;
  int y;
} point_t;

typedef enum {
  UP,
  DOWN,
  LEFT,
  RIGHT
} direction_t;

typedef struct {
  point_t position;
  direction_t direction;
} robot_t;

void init_robot(robot_t *robot) {
  robot->position.x = 0;
  robot->position.y = 0;
  robot->direction = UP;
}

void move_robot(robot_t *robot) {
  switch (robot->direction) {
  case UP:
    robot->position.y++;
    break;
  case DOWN:
    robot->position.y--;
    break;
  case LEFT:
    robot->position.x--;
    break;
  case RIGHT:
    robot->position.x++;
    break;
  }
}

void turn_robot(robot_t *robot, direction_t direction) {
  robot->direction = direction;
}

int main() {
  srand(time(NULL));

  robot_t robot;
  init_robot(&robot);

  for (int i = 0; i < 100; i++) {
    int x = rand() % MAX_X;
    int y = rand() % MAX_Y;

    while (robot.position.x != x || robot.position.y != y) {
      if (robot.position.x < x) {
        turn_robot(&robot, RIGHT);
      } else if (robot.position.x > x) {
        turn_robot(&robot, LEFT);
      }

      if (robot.position.y < y) {
        turn_robot(&robot, UP);
      } else if (robot.position.y > y) {
        turn_robot(&robot, DOWN);
      }

      move_robot(&robot);
    }

    printf("Robot reached point (%d, %d)\n", x, y);
  }

  return 0;
}