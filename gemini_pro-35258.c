//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];
int stack[WIDTH * HEIGHT];
int top = -1;

void generateMaze() {
  int i, j;

  // Initialize maze and visited arrays
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      maze[i][j] = 1; // 1 means wall
      visited[i][j] = 0; // 0 means unvisited
    }
  }

  // Start at the top-left corner
  int x = 0;
  int y = 0;

  // Push the starting cell onto the stack
  stack[++top] = x;
  stack[++top] = y;

  // While the stack is not empty
  while (top != -1) {
    // Pop the top cell from the stack
    x = stack[top--];
    y = stack[top--];

    // Mark the cell as visited
    visited[x][y] = 1;

    // Get a list of all unvisited neighbors
    int neighbors[4][2] = {{x - 1, y}, {x + 1, y}, {x, y - 1}, {x, y + 1}};
    int numNeighbors = 0;
    for (i = 0; i < 4; i++) {
      if (neighbors[i][0] >= 0 && neighbors[i][0] < WIDTH && neighbors[i][1] >= 0 && neighbors[i][1] < HEIGHT && !visited[neighbors[i][0]][neighbors[i][1]]) {
        numNeighbors++;
      }
    }

    // If there are any unvisited neighbors
    if (numNeighbors > 0) {
      // Push a random neighbor onto the stack
      int index = rand() % numNeighbors;
      for (i = 0; i < 4; i++) {
        if (neighbors[i][0] >= 0 && neighbors[i][0] < WIDTH && neighbors[i][1] >= 0 && neighbors[i][1] < HEIGHT && !visited[neighbors[i][0]][neighbors[i][1]]) {
          if (index == 0) {
            stack[++top] = neighbors[i][0];
            stack[++top] = neighbors[i][1];
            break;
          }
          index--;
        }
      }

      // Remove the wall between the current cell and the neighbor
      maze[x][y] = 0;
      maze[neighbors[i][0]][neighbors[i][1]] = 0;
    }
  }
}

void printMaze() {
  int i, j;

  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      if (maze[i][j] == 1) {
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