//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 25
#define MAZE_HEIGHT 25

int maze[MAZE_WIDTH][MAZE_HEIGHT];
int visited[MAZE_WIDTH][MAZE_HEIGHT];

void generateMaze() {
  // Initialize the maze and visited arrays
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = 1;
      visited[i][j] = 0;
    }
  }

  // Start the maze generation at a random cell
  int startX = rand() % MAZE_WIDTH;
  int startY = rand() % MAZE_HEIGHT;
  visited[startX][startY] = 1;

  // Recursively carve the maze
  carveMaze(startX, startY);
}

void carveMaze(int x, int y) {
  // Choose a random direction to carve
  int directions[4] = {0, 1, 2, 3};
  for (int i = 0; i < 4; i++) {
    int temp = directions[i];
    int r = rand() % (i + 1);
    directions[i] = directions[r];
    directions[r] = temp;
  }

  // Try to carve in each direction
  for (int i = 0; i < 4; i++) {
    int dx = 0;
    int dy = 0;
    switch (directions[i]) {
      case 0:
        dx = -1;
        break;
      case 1:
        dx = 1;
        break;
      case 2:
        dy = -1;
        break;
      case 3:
        dy = 1;
        break;
    }

    // Check if the cell in the chosen direction is valid
    int nx = x + dx;
    int ny = y + dy;
    if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && !visited[nx][ny]) {
      // Carve a passage in the chosen direction
      maze[nx][ny] = 0;
      maze[x][y] = 0;
      visited[nx][ny] = 1;

      // Recursively carve the maze from the new cell
      carveMaze(nx, ny);
    }
  }
}

void printMaze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Generate the maze
  generateMaze();

  // Print the maze
  printMaze();

  return 0;
}