//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create the robot
  struct robot {
    int x;
    int y;
    int direction;
  } robot;

  // Place the robot in a random location
  robot.x = rand() % MAX_X;
  robot.y = rand() % MAX_Y;

  // Set the robot's initial direction
  robot.direction = rand() % 4;

  // Main game loop
  while (1) {
    // Display the game board
    for (int i = 0; i < MAX_X; i++) {
      for (int j = 0; j < MAX_Y; j++) {
        if (i == robot.x && j == robot.y) {
          printf("R");
        } else {
          printf(".");
        }
      }
      printf("\n");
    }

    // Get the user's input
    char input;
    scanf(" %c", &input);

    // Move the robot
    switch (input) {
      case 'w':
        robot.y--;
        break;
      case 'a':
        robot.x--;
        break;
      case 's':
        robot.y++;
        break;
      case 'd':
        robot.x++;
        break;
      case 'q':
        exit(0);
        break;
    }

    // Wrap the robot around the edges of the board
    if (robot.x < 0) {
      robot.x = MAX_X - 1;
    } else if (robot.x >= MAX_X) {
      robot.x = 0;
    }
    if (robot.y < 0) {
      robot.y = MAX_Y - 1;
    } else if (robot.y >= MAX_Y) {
      robot.y = 0;
    }
  }

  return 0;
}