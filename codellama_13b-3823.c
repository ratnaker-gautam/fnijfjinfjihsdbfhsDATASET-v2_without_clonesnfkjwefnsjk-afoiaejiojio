//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
// Procedurally Generated Maze Example Program
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Maze definition
#define WIDTH 10
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

// Maze generation function
void generateMaze(int maze[WIDTH][HEIGHT]) {
  // Initialize maze with walls
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = WALL;
    }
  }

  // Generate random starting position
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;
  maze[x][y] = PATH;

  // Recursive maze generation
  generateMazeRecursive(maze, x, y);

  // Print maze
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Recursive maze generation function
void generateMazeRecursive(int maze[WIDTH][HEIGHT], int x, int y) {
  // Check if we've reached the edge of the maze
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  // Check if we've already visited this cell
  if (maze[x][y] != PATH) {
    return;
  }

  // Mark current cell as visited
  maze[x][y] = PATH;

  // Generate random neighbor cells
  int neighbors[4] = {x + 1, x - 1, y + 1, y - 1};
  int numNeighbors = 0;
  for (int i = 0; i < 4; i++) {
    if (neighbors[i] >= 0 && neighbors[i] < WIDTH && neighbors[i] >= 0 && neighbors[i] < HEIGHT) {
      numNeighbors++;
    }
  }

  // Generate random neighbor cell
  int neighbor = neighbors[rand() % numNeighbors];
  generateMazeRecursive(maze, neighbor, y);

  // Backtrack
  generateMazeRecursive(maze, x, y);
}

int main() {
  // Initialize random seed
  srand(time(NULL));

  // Generate maze
  int maze[WIDTH][HEIGHT];
  generateMaze(maze);

  return 0;
}