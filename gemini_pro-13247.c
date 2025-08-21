//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MOVE_FORWARD 1
#define MOVE_BACKWARD 2
#define TURN_LEFT 3
#define TURN_RIGHT 4

int obstacleDetected(int direction, int x, int y) {
  // Simulate obstacle detection based on direction and coordinates
  srand(time(NULL));
  int random = rand() % 10;
  return (random < 5);
}

void moveRobot(int direction, int x, int y) {
  switch (direction) {
    case MOVE_FORWARD:
      if (!obstacleDetected(direction, x, y)) {
        y++;
        printf("Moved forward to (%d, %d)\n", x, y);
      } else {
        printf("Obstacle detected while moving forward at (%d, %d)\n", x, y);
      }
      break;
    case MOVE_BACKWARD:
      if (!obstacleDetected(direction, x, y)) {
        y--;
        printf("Moved backward to (%d, %d)\n", x, y);
      } else {
        printf("Obstacle detected while moving backward at (%d, %d)\n", x, y);
      }
      break;
    case TURN_LEFT:
      if (!obstacleDetected(direction, x, y)) {
        x--;
        printf("Turned left to (%d, %d)\n", x, y);
      } else {
        printf("Obstacle detected while turning left at (%d, %d)\n", x, y);
      }
      break;
    case TURN_RIGHT:
      if (!obstacleDetected(direction, x, y)) {
        x++;
        printf("Turned right to (%d, %d)\n", x, y);
      } else {
        printf("Obstacle detected while turning right at (%d, %d)\n", x, y);
      }
      break;
  }
  moveRobotRecursive(direction, x, y);
}

void moveRobotRecursive(int direction, int x, int y) {
  // Recursively call moveRobot() based on a random direction
  srand(time(NULL));
  int randomDirection = rand() % 4 + 1;
  moveRobot(randomDirection, x, y);
}

int main() {
  int x = 0, y = 0;
  srand(time(NULL));
  int initialDirection = rand() % 4 + 1;
  printf("Initial position: (%d, %d)\n", x, y);
  moveRobotRecursive(initialDirection, x, y);
  return 0;
}