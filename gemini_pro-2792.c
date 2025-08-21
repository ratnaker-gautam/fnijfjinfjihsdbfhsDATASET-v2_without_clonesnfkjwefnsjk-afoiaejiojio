//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

int maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];

void generateMaze() {
  srand(time(NULL));
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = 1;
      visited[i][j] = 0;
    }
  }

  int currentX = 0;
  int currentY = 0;

  while (1) {
    int directions[4] = {0, 1, 2, 3};
    for (int k = 0; k < 4; k++) {
      int temp = directions[k];
      int random = rand() % 4;
      directions[k] = directions[random];
      directions[random] = temp;
    }

    for (int l = 0; l < 4; l++) {
      int nextX = currentX;
      int nextY = currentY;
      switch (directions[l]) {
        case 0:
          nextX--;
          break;
        case 1:
          nextY++;
          break;
        case 2:
          nextX++;
          break;
        case 3:
          nextY--;
          break;
      }

      if (nextX >= 0 && nextX < WIDTH && nextY >= 0 && nextY < HEIGHT && !visited[nextX][nextY]) {
        maze[currentX][currentY] &= ~(1 << directions[l]);
        maze[nextX][nextY] &= ~(1 << ((directions[l] + 2) % 4));
        currentX = nextX;
        currentY = nextY;
        visited[currentX][currentY] = 1;
        break;
      }
    }

    if (currentX == 0 && currentY == 0) {
      break;
    }
  }
}

void printMaze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze[i][j] & 1) {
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