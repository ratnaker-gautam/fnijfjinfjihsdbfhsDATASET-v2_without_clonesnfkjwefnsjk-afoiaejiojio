//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define GRIDSIZE ((WIDTH) * (HEIGHT))

typedef struct {
  int x, y;
} pos;

int grid[GRIDSIZE];
int temp_grid[GRIDSIZE];
int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int count;

int get_pos(int x, int y) { return y * WIDTH + x; }
int get_neighbors(int i) {
  int x = i % WIDTH;
  int y = i / WIDTH;
  int count = 0;
  for (int j = 0; j < 8; j++) {
    int nx = x + dx[j];
    int ny = y + dy[j];
    if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) continue;
    count += grid[get_pos(nx, ny)];
  }
  return count;
}
void update_cell(int i) {
  int neighbors = get_neighbors(i);
  if (grid[i] == 1) {
    temp_grid[i] = (neighbors == 2 || neighbors == 3);
  } else {
    temp_grid[i] = (neighbors == 3);
  }
}
void update_grid(void) {
  for (int i = 0; i < GRIDSIZE; i++) {
    grid[i] = temp_grid[i];
  }
}
void print_grid(void) {
  printf("\033[2J");
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (grid[get_pos(x, y)]) {
        printf("██");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
  printf("\n");
  fflush(stdout);
}
void init_rand(void) {
  for (int i = 0; i < GRIDSIZE; i++) {
    grid[i] = 0;
  }
  for (int i = 0; i < GRIDSIZE; i++) {
    if (rand() % 10 < 4) {
      grid[i] = 1;
      count++;
    }
  }
}
void print_stats(void) {
  printf("Alive: %d\n", count);
  if (count == GRIDSIZE) {
    printf("Full Grid!\n");
  } else if (count == 0) {
    printf("Empty Grid!\n");
  }
}
int main(void) {
  srand(time(NULL));
  init_rand();
  while (1) {
    print_grid();
    print_stats();
    for (int i = 0; i < GRIDSIZE; i++) {
      update_cell(i);
    }
    update_grid();
    usleep(100000);
  }
  return 0;
}