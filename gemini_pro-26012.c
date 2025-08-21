//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[WIDTH][HEIGHT];

void generateMaze() {
  int i, j;

  // Initialize the maze to all walls
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      maze[i][j] = 1;
    }
  }

  // Create the start and end points
  maze[0][0] = 0;
  maze[WIDTH - 1][HEIGHT - 1] = 0;

  // Create the main loop
  while (1) {
    // Get a random cell
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // If the cell is not a wall, skip it
    if (maze[x][y] == 0) {
      continue;
    }

    // Get the neighboring cells
    int neighbors[4][2] = {{x - 1, y}, {x + 1, y}, {x, y - 1}, {x, y + 1}};

    // Count the number of neighboring cells that are not walls
    int numNeighbors = 0;
    for (i = 0; i < 4; i++) {
      if (neighbors[i][0] >= 0 && neighbors[i][0] < WIDTH && neighbors[i][1] >= 0 && neighbors[i][1] < HEIGHT && maze[neighbors[i][0]][neighbors[i][1]] == 0) {
        numNeighbors++;
      }
    }

    // If the cell has more than 1 neighbor, skip it
    if (numNeighbors > 1) {
      continue;
    }

    // Choose a random neighboring cell
    int neighbor = rand() % 4;

    // Break down the wall between the cell and the neighbor
    maze[x][y] = 0;
    maze[neighbors[neighbor][0]][neighbors[neighbor][1]] = 0;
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