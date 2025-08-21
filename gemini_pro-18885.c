//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROBOT_X 5
#define ROBOT_Y 5

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  Position position;
  int direction;
} Robot;

void move_robot(Robot *robot, int direction) {
  switch (direction) {
    case 0: // up
      robot->position.y--;
      break;
    case 1: // right
      robot->position.x++;
      break;
    case 2: // down
      robot->position.y++;
      break;
    case 3: // left
      robot->position.x--;
      break;
  }
}

int main() {
  srand(time(NULL));

  Robot robot = {
    .position = {
      .x = ROBOT_X,
      .y = ROBOT_Y,
    },
    .direction = 0,
  };

  for (int i = 0; i < 100; i++) {
    int direction = rand() % 4;

    move_robot(&robot, direction);

    printf("Robot position: (%d, %d)\n", robot.position.x, robot.position.y);
  }

  return 0;
}