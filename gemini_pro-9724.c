//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[HEIGHT][WIDTH];

void generateMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  int x = 0;
  int y = 0;

  while (1) {
    int directions[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
      int index = rand() % 4;
      int temp = directions[i];
      directions[i] = directions[index];
      directions[index] = temp;
    }

    for (int i = 0; i < 4; i++) {
      int dx = 0;
      int dy = 0;

      switch (directions[i]) {
        case 0:
          dx = 1;
          break;
        case 1:
          dy = 1;
          break;
        case 2:
          dx = -1;
          break;
        case 3:
          dy = -1;
          break;
      }

      if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT && maze[y + dy][x + dx] == 1) {
        maze[y][x] = 0;
        maze[y + dy][x + dx] = 0;
        x += dx;
        y += dy;
        break;
      }
    }

    if (x == WIDTH - 1 && y == HEIGHT - 1) {
      break;
    }
  }
}

void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("█");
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