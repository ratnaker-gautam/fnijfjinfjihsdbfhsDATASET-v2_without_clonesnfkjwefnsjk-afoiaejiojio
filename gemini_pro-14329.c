//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FALSE 0
#define TRUE 1

typedef struct {
  int x;
  int y;
} point;

int maze[10][10];

void printMaze() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

void generateMaze(int x, int y) {
  maze[x][y] = TRUE;

  while (TRUE) {
    int directions[] = {0, 1, 2, 3};
    int numDirections = 4;
    for (int i = 0; i < numDirections;) {
      int direction = directions[rand() % numDirections];
      int newX = x;
      int newY = y;
      switch (direction) {
      case 0:
        newX--;
        break;
      case 1:
        newY++;
        break;
      case 2:
        newX++;
        break;
      case 3:
        newY--;
        break;
      }
      if (newX >= 0 && newX < 10 && newY >= 0 && newY < 10 && !maze[newX][newY]) {
        maze[newX][newY] = TRUE;
        generateMaze(newX, newY);
        break;
      } else {
        directions[i] = directions[numDirections - 1];
        numDirections--;
      }
    }
    if (numDirections == 0) {
      break;
    }
  }
}

int main() {
  srand(time(NULL));

  generateMaze(0, 0);
  printMaze();

  return 0;
}