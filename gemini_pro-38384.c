//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define QUIT 'q'

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the car
  int x = 0;
  int y = 0;
  int direction = 0; // 0 = up, 1 = right, 2 = down, 3 = left

  // Main game loop
  while (1) {
    // Get the user's input
    char input = getchar();

    // Update the car's position and direction based on the user's input
    switch (input) {
      case UP:
        if (direction == 0) {
          y--;
        } else if (direction == 1) {
          x++;
        } else if (direction == 2) {
          y++;
        } else if (direction == 3) {
          x--;
        }
        break;
      case DOWN:
        if (direction == 0) {
          y++;
        } else if (direction == 1) {
          x--;
        } else if (direction == 2) {
          y--;
        } else if (direction == 3) {
          x++;
        }
        break;
      case LEFT:
        if (direction == 0) {
          x--;
        } else if (direction == 1) {
          y--;
        } else if (direction == 2) {
          x++;
        } else if (direction == 3) {
          y++;
        }
        break;
      case RIGHT:
        if (direction == 0) {
          x++;
        } else if (direction == 1) {
          y++;
        } else if (direction == 2) {
          x--;
        } else if (direction == 3) {
          y--;
        }
        break;
      case QUIT:
        return 0;
        break;
      default:
        break;
    }

    // Print the car's position and direction
    printf("Car is at (%d, %d) and facing %d\n", x, y, direction);
  }

  return 0;
}