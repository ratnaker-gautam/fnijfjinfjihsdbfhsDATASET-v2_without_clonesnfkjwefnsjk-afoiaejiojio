//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot struct
typedef struct Robot {
  int x, y;
  int direction;
} Robot;

// Robot movement functions
void moveForward(Robot *robot) {
  switch (robot->direction) {
    case 0:
      robot->y++;
      break;
    case 1:
      robot->x++;
      break;
    case 2:
      robot->y--;
      break;
    case 3:
      robot->x--;
      break;
  }
}

void turnLeft(Robot *robot) { robot->direction = (robot->direction + 1) % 4; }

void turnRight(Robot *robot) { robot->direction = (robot->direction - 1) % 4; }

// Main function
int main() {
  // Initialize random seed
  srand(time(NULL));

  // Create a robot
  Robot robot = {0, 0, 0};

  // Move the robot randomly
  for (int i = 0; i < 100; i++) {
    int randomNumber = rand() % 4;
    switch (randomNumber) {
      case 0:
        moveForward(&robot);
        break;
      case 1:
        turnLeft(&robot);
        break;
      case 2:
        turnRight(&robot);
        break;
      case 3:
        // Do nothing
        break;
    }
  }

  // Print the robot's final position
  printf("The robot's final position is (%d, %d)\n", robot.x, robot.y);

  return 0;
}