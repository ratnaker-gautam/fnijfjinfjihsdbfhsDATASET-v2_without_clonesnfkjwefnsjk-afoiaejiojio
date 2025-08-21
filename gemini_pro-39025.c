//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define X 100
#define Y 100

int main() {
  int maze[X][Y];
  int x, y;
  srand(time(NULL));

  // Initialize the maze
  for (x = 0; x < X; x++) {
    for (y = 0; y < Y; y++) {
      maze[x][y] = 1;
    }
  }

  // Create the maze
  x = rand() % X;
  y = rand() % Y;
  maze[x][y] = 0;
  while (1) {
    // Choose a random direction
    int direction = rand() % 4;

    // Move in that direction
    switch (direction) {
    case 0:  // North
      if (x > 0 && maze[x - 1][y] == 1) {
        x--;
        maze[x][y] = 0;
      }
      break;
    case 1:  // East
      if (y < Y - 1 && maze[x][y + 1] == 1) {
        y++;
        maze[x][y] = 0;
      }
      break;
    case 2:  // South
      if (x < X - 1 && maze[x + 1][y] == 1) {
        x++;
        maze[x][y] = 0;
      }
      break;
    case 3:  // West
      if (y > 0 && maze[x][y - 1] == 1) {
        y--;
        maze[x][y] = 0;
      }
      break;
    }

    // Check if we have reached the end of the maze
    if (x == X - 1 && y == Y - 1) {
      break;
    }
  }

  // Print the maze
  for (x = 0; x < X; x++) {
    for (y = 0; y < Y; y++) {
      printf("%c", maze[x][y] == 0 ? ' ' : '#');
    }
    printf("\n");
  }

  return 0;
}