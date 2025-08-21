//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  srand(time(NULL));

  char grid[HEIGHT][WIDTH];

  // Initialize the grid with empty spaces
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }

  // Add some walls
  for (int i = 0; i < HEIGHT; i++) {
    grid[i][0] = '#';
    grid[i][WIDTH - 1] = '#';
  }
  for (int j = 0; j < WIDTH; j++) {
    grid[0][j] = '#';
    grid[HEIGHT - 1][j] = '#';
  }

  // Add some obstacles
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (rand() % 10 == 0) {
        grid[i][j] = '#';
      }
    }
  }

  // Add the player
  grid[HEIGHT / 2][WIDTH / 2] = '@';

  // Print the grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }

  return 0;
}