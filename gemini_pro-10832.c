//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: cheerful
#include <stdlib.h>
#include <stdio.h>

#define WIDTH 15
#define HEIGHT 15

int maze[HEIGHT][WIDTH];

void generateMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  int visited[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      visited[i][j] = 0;
    }
  }

  int startX = rand() % WIDTH;
  int startY = rand() % HEIGHT;

  visited[startX][startY] = 1;

  int stackX[WIDTH * HEIGHT];
  int stackY[WIDTH * HEIGHT];
  int stackPtr = 0;

  while (stackPtr > 0) {
    int x = stackX[stackPtr - 1];
    int y = stackY[stackPtr - 1];
    stackPtr--;

    int unvisitedNeighbors = 0;
    int directions[4];
    if (x > 0 && !visited[y][x - 1]) {
      directions[unvisitedNeighbors++] = -1;
    }
    if (y > 0 && !visited[y - 1][x]) {
      directions[unvisitedNeighbors++] = -WIDTH;
    }
    if (x < WIDTH - 1 && !visited[y][x + 1]) {
      directions[unvisitedNeighbors++] = 1;
    }
    if (y < HEIGHT - 1 && !visited[y + 1][x]) {
      directions[unvisitedNeighbors++] = WIDTH;
    }

    if (unvisitedNeighbors > 0) {
      int direction = directions[rand() % unvisitedNeighbors];
      maze[y][x] |= direction;
      visited[y][x] = 1;
      stackX[stackPtr] = x + (direction % WIDTH);
      stackY[stackPtr] = y + (direction / WIDTH);
      stackPtr++;
    }
  }
}

void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (j == 0) {
        printf("+");
      }
      if (maze[i][j] & 1) {
        printf("---+");
      } else {
        printf("    +");
      }
    }
    printf("\n");
    for (int j = 0; j < WIDTH; j++) {
      if (i == 0) {
        printf("+");
      }
      if (maze[i][j] & WIDTH) {
        printf("    |");
      } else {
        printf("----+");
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