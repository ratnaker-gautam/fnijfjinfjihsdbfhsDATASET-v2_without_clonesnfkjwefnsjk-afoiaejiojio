//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];

void generate_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;

  maze[y][x] = 0;

  int directions[4] = {0, 1, 2, 3};

  while (1) {
    int count = 0;

    for (int i = 0; i < 4; i++) {
      int dx = x + (i % 2) * (i / 2 - 1);
      int dy = y + (i / 2) * (1 - i % 2);

      if (dx >= 0 && dx < WIDTH && dy >= 0 && dy < HEIGHT && maze[dy][dx] == 1) {
        count++;
      }
    }

    if (count == 0) {
      break;
    }

    int dir = directions[rand() % count];

    int dx = x + (dir % 2) * (dir / 2 - 1);
    int dy = y + (dir / 2) * (1 - dir % 2);

    maze[dy][dx] = 0;

    int temp = directions[count - 1];
    directions[count - 1] = directions[dir];
    directions[dir] = temp;

    x = dx;
    y = dy;
  }
}

void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 0) {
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

  generate_maze();

  print_maze();

  return 0;
}