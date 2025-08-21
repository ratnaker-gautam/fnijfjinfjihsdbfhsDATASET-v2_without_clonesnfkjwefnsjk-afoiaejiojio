//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define GRID_SIZE 100
#define MAX_TRIES 100000

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the grid
  int grid[GRID_SIZE][GRID_SIZE];

  // Initialize the grid to be empty
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  // Generate the dungeon
  int tries = 0;
  while (tries < MAX_TRIES) {
    // Pick a random point on the grid
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;

    // If the point is already occupied, try again
    if (grid[x][y] != 0) {
      tries++;
      continue;
    }

    // Create a new room at the point
    int room_size = rand() % 10 + 5;
    for (int i = x - room_size / 2; i <= x + room_size / 2; i++) {
      for (int j = y - room_size / 2; j <= y + room_size / 2; j++) {
        if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE) {
          grid[i][j] = 1;
        }
      }
    }

    // Create a corridor to the room
    int corridor_x = rand() % GRID_SIZE;
    int corridor_y = rand() % GRID_SIZE;
    grid[corridor_x][corridor_y] = 1;
    while (corridor_x != x || corridor_y != y) {
      if (rand() % 2 == 0) {
        if (corridor_x < x) {
          corridor_x++;
        } else if (corridor_x > x) {
          corridor_x--;
        }
      } else {
        if (corridor_y < y) {
          corridor_y++;
        } else if (corridor_y > y) {
          corridor_y--;
        }
      }
      grid[corridor_x][corridor_y] = 1;
    }

    tries++;
  }

  // Print the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] == 0) {
        printf(" ");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }

  return 0;
}