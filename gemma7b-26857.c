//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define NUM_ROBOTS 10

typedef struct Robot {
  int x;
  int y;
  int direction;
  int speed;
} Robot;

void move_robot(Robot *robot) {
  switch (robot->direction) {
    case 0:
      robot->x++;
      break;
    case 1:
      robot->y++;
      break;
    case 2:
      robot->x--;
      break;
    case 3:
      robot->y--;
      break;
  }

  robot->speed++;

  if (robot->speed > 5) {
    robot->speed = 5;
  }
}

int main() {
  Robot robots[NUM_ROBOTS];

  for (int i = 0; i < NUM_ROBOTS; i++) {
    robots[i].x = i;
    robots[i].y = i;
    robots[i].direction = rand() % 4;
    robots[i].speed = 1;
  }

  while (1) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
      move_robot(&robots[i]);
    }

    sleep(1);
  }

  return 0;
}