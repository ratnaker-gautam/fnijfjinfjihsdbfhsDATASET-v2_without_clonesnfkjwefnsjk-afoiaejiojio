//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

#define ALIVE '*'
#define DEAD ' '

int main() {
  char world[HEIGHT][WIDTH], newWorld[HEIGHT][WIDTH];
  int i, j, k, l;

  // Initialize the world with a random pattern
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      world[i][j] = rand() % 2 ? ALIVE : DEAD;
    }
  }

  // Display the world
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf("%c", world[i][j]);
    }
    printf("\n");
  }

  // Iterate through the world and update the newWorld
  for (i = 1; i < HEIGHT - 1; i++) {
    for (j = 1; j < WIDTH - 1; j++) {
      // Count the number of alive neighbors
      int count = 0;
      for (k = -1; k <= 1; k++) {
        for (l = -1; l <= 1; l++) {
          count += world[i + k][j + l] == ALIVE;
        }
      }

      // Update the newWorld
      if (world[i][j] == ALIVE) {
        newWorld[i][j] = count == 2 || count == 3 ? ALIVE : DEAD;
      } else {
        newWorld[i][j] = count == 3 ? ALIVE : DEAD;
      }
    }
  }

  // Copy the newWorld to the world
  memcpy(world, newWorld, sizeof(world));

  // Display the new world
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf("%c", world[i][j]);
    }
    printf("\n");
  }

  return 0;
}