//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>

int main() {
  // Define the robot's initial position
  int x = 0, y = 0;

  // Define the direction the robot is facing
  int direction = 0; // 0 = forward, 1 = right, 2 = backward, 3 = left

  // Define the robot's speed
  int speed = 10;

  // Loop indefinitely to read user input and control the robot's movement
  while (1) {
    printf("Enter a command: ");
    char command = getchar();

    // Handle the different commands
    switch (command) {
      case 'f': // Move forward
        x += speed;
        y += speed;
        break;
      case 'b': // Move backward
        x -= speed;
        y -= speed;
        break;
      case 'l': // Turn left
        if (direction!= 0) {
          direction = (direction + 1) % 4; // Rotate direction counter-clockwise
        }
        break;
      case 'r': // Turn right
        if (direction!= 3) {
          direction = (direction + 3) % 4; // Rotate direction clockwise
        }
        break;
      case 'q': // Stop
        x = 0;
        y = 0;
        direction = 0;
        break;
      default:
        printf("Invalid command\n");
        break;
    }
  }

  return 0;
}