//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef enum { ALIVE, DEAD } cell_state;

struct cell {
  cell_state state;
  int neighbors;
};

struct game {
  struct cell grid[HEIGHT][WIDTH];
};

void init_game(struct game *g) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      g->grid[i][j].state = rand() % 2 ? ALIVE : DEAD;
      g->grid[i][j].neighbors = 0;
    }
  }
}

void print_game(const struct game *g) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", g->grid[i][j].state == ALIVE ? '#' : ' ');
    }
    putchar('\n');
  }
}

void count_neighbors(struct game *g) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      g->grid[i][j].neighbors = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (di == 0 && dj == 0) continue;
          int ni = (i + di + HEIGHT) % HEIGHT;
          int nj = (j + dj + WIDTH) % WIDTH;
          if (g->grid[ni][nj].state == ALIVE) g->grid[i][j].neighbors++;
        }
      }
    }
  }
}

void update_game(struct game *g) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int n = g->grid[i][j].neighbors;
      if (g->grid[i][j].state == ALIVE && (n < 2 || n > 3))
        g->grid[i][j].state = DEAD;
      else if (g->grid[i][j].state == DEAD && n == 3)
        g->grid[i][j].state = ALIVE;
    }
  }
}

int main() {
  struct game g;
  init_game(&g);
  print_game(&g);
  while (1) {
    count_neighbors(&g);
    update_game(&g);
    print_game(&g);
    getchar();
  }
  return 0;
}