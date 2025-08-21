//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[WIDTH][HEIGHT];

void generateMaze(int x, int y) {
  maze[x][y] = 1;

  int directions[4];
  directions[0] = 0; // up
  directions[1] = 1; // right
  directions[2] = 2; // down
  directions[3] = 3; // left

  for (int i = 0; i < 4; i++) {
    int index = rand() % 4;
    int direction = directions[index];

    switch (direction) {
      case 0:
        if (y > 0 && maze[x][y - 1] == 0) {
          generateMaze(x, y - 1);
        }
        break;
      case 1:
        if (x < WIDTH - 1 && maze[x + 1][y] == 0) {
          generateMaze(x + 1, y);
        }
        break;
      case 2:
        if (y < HEIGHT - 1 && maze[x][y + 1] == 0) {
          generateMaze(x, y + 1);
        }
        break;
      case 3:
        if (x > 0 && maze[x - 1][y] == 0) {
          generateMaze(x - 1, y);
        }
        break;
    }
  }
}

void printMaze() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (maze[x][y] == 0) {
        printf(" ");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  generateMaze(0, 0);
  printMaze();

  return 0;
}