//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];

void generateMaze() {
  int x, y;
  int dx, dy;
  int stack[100][2];
  int top = 0;

  for (x = 0; x < WIDTH; x++) {
    for (y = 0; y < HEIGHT; y++) {
      maze[x][y] = 1;  // 1 means wall
    }
  }

  // Start at the top left corner
  x = 0;
  y = 0;

  // Push the starting position onto the stack
  stack[top][0] = x;
  stack[top][1] = y;
  top++;

  while (top > 0) {
    // Pop the top of the stack
    x = stack[top - 1][0];
    y = stack[top - 1][1];
    top--;

    // Mark the current cell as visited
    maze[x][y] = 0;  // 0 means path

    // Get the possible directions to move
    int directions[4];
    directions[0] = x - 1;
    directions[1] = y - 1;
    directions[2] = x + 1;
    directions[3] = y + 1;

    // Shuffle the directions
    for (int i = 0; i < 4; i++) {
      int r = rand() % 4;
      int tmp = directions[i];
      directions[i] = directions[r];
      directions[r] = tmp;
    }

    // Try each direction in the shuffled order
    for (int i = 0; i < 4; i++) {
      dx = directions[i] % WIDTH;
      dy = directions[i] / WIDTH;

      // Check if the direction is valid
      if (dx >= 0 && dx < WIDTH && dy >= 0 && dy < HEIGHT && maze[dx][dy] == 1) {
        // Push the new position onto the stack
        stack[top][0] = dx;
        stack[top][1] = dy;
        top++;

        // Move to the new position
        x = dx;
        y = dy;

        // Break out of the loop
        break;
      }
    }
  }
}

void printMaze() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (maze[x][y] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  generateMaze();
  printMaze();
  return 0;
}