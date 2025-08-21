//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: medieval
/*
 * Medieval Maze
 * Generated using a recursive backtracking algorithm
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Maze structure
typedef struct {
  int x, y;
  int visited;
} Cell;

// Maze array
Cell maze[WIDTH][HEIGHT];

// Procedurally generate a maze
void generateMaze() {
  // Initialize the maze
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j].x = i;
      maze[i][j].y = j;
      maze[i][j].visited = 0;
    }
  }

  // Start at a random position
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;

  // Recursively generate the maze
  generateMazeRecursive(x, y);
}

// Recursive function to generate the maze
void generateMazeRecursive(int x, int y) {
  // Mark the current cell as visited
  maze[x][y].visited = 1;

  // Generate a random direction
  int direction = rand() % 4;

  // Move in the chosen direction
  switch (direction) {
    case 0: // North
      if (y > 0 && !maze[x][y - 1].visited) {
        generateMazeRecursive(x, y - 1);
      }
      break;
    case 1: // South
      if (y < HEIGHT - 1 && !maze[x][y + 1].visited) {
        generateMazeRecursive(x, y + 1);
      }
      break;
    case 2: // West
      if (x > 0 && !maze[x - 1][y].visited) {
        generateMazeRecursive(x - 1, y);
      }
      break;
    case 3: // East
      if (x < WIDTH - 1 && !maze[x + 1][y].visited) {
        generateMazeRecursive(x + 1, y);
      }
      break;
  }
}

// Print the maze
void printMaze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze[i][j].visited) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize random seed
  srand(time(NULL));

  // Generate the maze
  generateMaze();

  // Print the maze
  printMaze();

  return 0;
}