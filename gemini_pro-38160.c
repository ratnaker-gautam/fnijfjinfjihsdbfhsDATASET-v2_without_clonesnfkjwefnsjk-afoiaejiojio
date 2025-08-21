//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

int maze[HEIGHT][WIDTH];

void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

void generateMaze() {
  srand(time(NULL));

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  int x = 1, y = 1;
  maze[x][y] = ' ';

  while (x != WIDTH - 2 || y != HEIGHT - 2) {
    int directions[4];
    directions[0] = x + 1;
    directions[1] = x - 1;
    directions[2] = y + 1;
    directions[3] = y - 1;

    int numDirections = 4;

    for (int i = 0; i < numDirections; i++) {
      int index = rand() % numDirections;
      int d = directions[index];

      if (d >= 0 && d < WIDTH && maze[d][y] == '#' && (d != x || y == 1)) {
        maze[d][y] = ' ';
        maze[x][y] = ' ';
        x = d;
        break;
      } else if (d >= 0 && d < HEIGHT && maze[x][d] == '#' && (d != y || x == 1)) {
        maze[x][d] = ' ';
        maze[x][y] = ' ';
        y = d;
        break;
      } else {
        directions[index] = directions[numDirections - 1];
        numDirections--;
      }
    }
  }
}

int main() {
  generateMaze();
  printMaze();

  return 0;
}