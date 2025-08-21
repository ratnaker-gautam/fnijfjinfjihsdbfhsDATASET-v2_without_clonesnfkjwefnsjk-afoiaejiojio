//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];

void generateMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  srand(time(NULL));

  int x = 0;
  int y = 0;

  while (x != WIDTH - 1 || y != HEIGHT - 1) {
    int direction = rand() % 4;

    switch (direction) {
      case 0:  // Up
        if (y > 0 && maze[y - 1][x] == 1) {
          maze[y - 1][x] = 0;
          y--;
        }
        break;
      case 1:  // Right
        if (x < WIDTH - 1 && maze[y][x + 1] == 1) {
          maze[y][x + 1] = 0;
          x++;
        }
        break;
      case 2:  // Down
        if (y < HEIGHT - 1 && maze[y + 1][x] == 1) {
          maze[y + 1][x] = 0;
          y++;
        }
        break;
      case 3:  // Left
        if (x > 0 && maze[y][x - 1] == 1) {
          maze[y][x - 1] = 0;
          x--;
        }
        break;
    }
  }
}

void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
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
  generateMaze();
  printMaze();
  return 0;
}