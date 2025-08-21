//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generateMaze() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      maze[y][x] = 1;
    }
  }

  int x = 0;
  int y = 0;

  while (1) {
    int directions[4];

    directions[0] = (x > 0) ? maze[y][x - 1] : 0;
    directions[1] = (y > 0) ? maze[y - 1][x] : 0;
    directions[2] = (x < WIDTH - 1) ? maze[y][x + 1] : 0;
    directions[3] = (y < HEIGHT - 1) ? maze[y + 1][x] : 0;

    int numDirections = 0;
    for (int i = 0; i < 4; i++) {
      if (directions[i] == 0) {
        numDirections++;
      }
    }

    if (numDirections == 0) {
      break;
    }

    int direction = rand() % numDirections;

    for (int i = 0; i < 4; i++) {
      if (directions[i] == 0) {
        if (direction == 0) {
          maze[y][x - 1] = 0;
          x--;
        } else if (direction == 1) {
          maze[y - 1][x] = 0;
          y--;
        } else if (direction == 2) {
          maze[y][x + 1] = 0;
          x++;
        } else if (direction == 3) {
          maze[y + 1][x] = 0;
          y++;
        }
        break;
      }
      direction--;
    }
  }
}

void printMaze() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (maze[y][x] == 1) {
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