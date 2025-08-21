//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  int x, y;
  char grid[HEIGHT][WIDTH];

  // Initialize the grid with stars
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      grid[y][x] = '*';
    }
  }

  // Place the player's ship in the center of the grid
  grid[HEIGHT / 2][WIDTH / 2] = '>';

  // Generate a random number seed
  srand(time(NULL));

  // Generate a random number of stars to add to the grid
  int num_stars = rand() % 50;

  // Add the stars to the grid
  for (int i = 0; i < num_stars; i++) {
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    grid[y][x] = '*';
  }

  // Generate a random number of obstacles to add to the grid
  int num_obstacles = rand() % 20;

  // Add the obstacles to the grid
  for (int i = 0; i < num_obstacles; i++) {
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    grid[y][x] = '#';
  }

  // Print the grid to the console
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      printf("%c", grid[y][x]);
    }
    printf("\n");
  }

  return 0;
}