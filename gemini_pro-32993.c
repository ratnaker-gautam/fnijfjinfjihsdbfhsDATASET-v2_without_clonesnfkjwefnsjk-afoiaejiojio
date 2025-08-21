//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void generateMaze() {
  int i, j;
  srand(time(NULL));

  // Initialize the maze and visited arrays
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      maze[i][j] = 1; // Wall
      visited[i][j] = 0;
    }
  }

  // Set the starting point
  int x = 0;
  int y = 0;

  // Generate the maze
  while (1) {
    // Mark the current cell as visited
    visited[x][y] = 1;

    // Choose a random direction to move
    int direction = rand() % 4;

    switch (direction) {
      case 0: // North
        if (x > 0 && !visited[x - 1][y]) {
          maze[x][y] = 0; // Remove the wall
          x--;
        }
        break;
      case 1: // East
        if (y < WIDTH - 1 && !visited[x][y + 1]) {
          maze[x][y] = 0; // Remove the wall
          y++;
        }
        break;
      case 2: // South
        if (x < HEIGHT - 1 && !visited[x + 1][y]) {
          maze[x][y] = 0; // Remove the wall
          x++;
        }
        break;
      case 3: // West
        if (y > 0 && !visited[x][y - 1]) {
          maze[x][y] = 0; // Remove the wall
          y--;
        }
        break;
    }

    // Check if the maze is complete
    int complete = 1;
    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        if (!visited[i][j]) {
          complete = 0;
          break;
        }
      }
    }

    if (complete) {
      break;
    }
  }
}

void printMaze() {
  int i, j;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      if (maze[i][j]) {
        printf("#"); // Wall
      } else {
        printf(" "); // Open space
      }
    }
    printf("\n");
  }
}

int main() {
  generateMaze();
  printMaze();
  return 0;
}