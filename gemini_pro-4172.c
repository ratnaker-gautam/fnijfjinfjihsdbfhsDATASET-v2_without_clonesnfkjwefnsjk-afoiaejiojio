//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a robot
  struct robot {
    int x;
    int y;
    int direction;
  };

  struct robot robot;
  robot.x = 0;
  robot.y = 0;
  robot.direction = rand() % 4;

  // Move the robot around the room
  for (int i = 0; i < 100; i++) {
    // Get a random movement
    int movement = rand() % 4;

    // Move the robot
    switch (movement) {
      case 0:
        robot.x++;
        break;
      case 1:
        robot.x--;
        break;
      case 2:
        robot.y++;
        break;
      case 3:
        robot.y--;
        break;
    }

    // Wrap the robot around the room
    if (robot.x < 0) {
      robot.x = 9;
    } else if (robot.x > 9) {
      robot.x = 0;
    }

    if (robot.y < 0) {
      robot.y = 9;
    } else if (robot.y > 9) {
      robot.y = 0;
    }

    // Print the robot's position
    printf("The robot is at (%d, %d)\n", robot.x, robot.y);
  }

  return 0;
}