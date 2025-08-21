//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define ALIVE 'O'
#define DEAD ' '

char world[HEIGHT][WIDTH];

void init_world() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      world[i][j] = rand() % 2 == 0 ? ALIVE : DEAD;
    }
  }
}

void print_world() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", world[i][j]);
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      if (world[(x + i + HEIGHT) % HEIGHT][(y + j + WIDTH) % WIDTH] == ALIVE) {
        count++;
      }
    }
  }
  return count;
}

void update_world() {
  char new_world[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (world[i][j] == ALIVE) {
        new_world[i][j] = neighbors == 2 || neighbors == 3 ? ALIVE : DEAD;
      } else {
        new_world[i][j] = neighbors == 3 ? ALIVE : DEAD;
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      world[i][j] = new_world[i][j];
    }
  }
}

int main() {
  srand(time(NULL));
  init_world();
  print_world();
  while (1) {
    update_world();
    print_world();
    getchar();
  }
  return 0;
}