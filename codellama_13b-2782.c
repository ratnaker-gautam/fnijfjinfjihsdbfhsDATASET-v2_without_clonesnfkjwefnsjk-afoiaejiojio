//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAZE_WIDTH 100
#define MAZE_HEIGHT 100
#define CELL_SIZE 10

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  int x1;
  int y1;
  int x2;
  int y2;
} Wall;

typedef struct {
  Position position;
  int visited;
  int distance;
} Cell;

void generate_maze(Cell maze[][MAZE_HEIGHT], int rows, int cols) {
  srand(time(NULL));
  int row, col;
  int i;

  for (row = 0; row < rows; row++) {
    for (col = 0; col < cols; col++) {
      maze[row][col].position.x = col * CELL_SIZE;
      maze[row][col].position.y = row * CELL_SIZE;
      maze[row][col].visited = 0;
      maze[row][col].distance = 0;
    }
  }

  for (i = 0; i < rows * cols / 2; i++) {
    int x1 = rand() % rows;
    int y1 = rand() % cols;
    int x2 = rand() % rows;
    int y2 = rand() % cols;

    while (x1 == x2 && y1 == y2) {
      x2 = rand() % rows;
      y2 = rand() % cols;
    }

    Wall wall = {x1, y1, x2, y2};
    maze[x1][y1].visited = 1;
    maze[x2][y2].visited = 1;
  }

  for (row = 0; row < rows; row++) {
    for (col = 0; col < cols; col++) {
      if (maze[row][col].visited == 1) {
        if (row > 0 && maze[row - 1][col].visited == 0) {
          maze[row - 1][col].distance++;
        }
        if (row < rows - 1 && maze[row + 1][col].visited == 0) {
          maze[row + 1][col].distance++;
        }
        if (col > 0 && maze[row][col - 1].visited == 0) {
          maze[row][col - 1].distance++;
        }
        if (col < cols - 1 && maze[row][col + 1].visited == 0) {
          maze[row][col + 1].distance++;
        }
      }
    }
  }

  for (row = 0; row < rows; row++) {
    for (col = 0; col < cols; col++) {
      if (maze[row][col].distance > 0) {
        printf("Cell: (%d, %d) distance: %d\n", row, col, maze[row][col].distance);
      }
    }
  }
}

int main() {
  Cell maze[MAZE_HEIGHT][MAZE_WIDTH];
  generate_maze(maze, MAZE_HEIGHT, MAZE_WIDTH);
  return 0;
}