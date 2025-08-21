//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

char maze[HEIGHT][WIDTH];

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  // Create the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == '#') {
        maze[i][j] = '.';
        // Carve a path
        int directions[4] = {0, 1, 2, 3};
        while (directions[0] != directions[1] || directions[1] != directions[2] || directions[2] != directions[3]) {
          // Shuffle the directions
          for (int k = 0; k < 4; k++) {
            int r = rand() % 4;
            int tmp = directions[k];
            directions[k] = directions[r];
            directions[r] = tmp;
          }
          // Try each direction
          for (int k = 0; k < 4; k++) {
            int di = 0, dj = 0;
            switch (directions[k]) {
              case 0:
                di = -1;
                dj = 0;
                break;
              case 1:
                di = 0;
                dj = 1;
                break;
              case 2:
                di = 1;
                dj = 0;
                break;
              case 3:
                di = 0;
                dj = -1;
                break;
            }
            if (i + di >= 0 && i + di < HEIGHT && j + dj >= 0 && j + dj < WIDTH && maze[i + di][j + dj] == '#') {
              maze[i + di][j + dj] = '.';
              i += di;
              j += dj;
              break;
            }
          }
        }
      }
    }
  }

  // Print the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }

  return 0;
}