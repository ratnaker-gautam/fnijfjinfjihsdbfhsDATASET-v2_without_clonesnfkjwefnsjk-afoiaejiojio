//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdlib.h>
#include <stdio.h>

#define SIZE 10
#define PROB 0.5

typedef struct {
  int top;
  int bottom;
  int left;
  int right;
} site_t;

typedef struct {
  site_t *sites;
  int size;
} grid_t;

grid_t *create_grid(int size) {
  grid_t *grid = malloc(sizeof(grid_t));
  grid->size = size;
  grid->sites = malloc(sizeof(site_t) * size * size);
  return grid;
}

void destroy_grid(grid_t *grid) {
  free(grid->sites);
  free(grid);
}

void print_grid(grid_t *grid) {
  for (int i = 0; i < grid->size; i++) {
    for (int j = 0; j < grid->size; j++) {
      printf("%c", grid->sites[i * grid->size + j].top ? '#' : '.');
    }
    printf("\n");
  }
}

void generate_grid(grid_t *grid) {
  for (int i = 0; i < grid->size; i++) {
    for (int j = 0; j < grid->size; j++) {
      grid->sites[i * grid->size + j].top = (rand() % 100) < (PROB * 100);
      grid->sites[i * grid->size + j].bottom = 0;
      grid->sites[i * grid->size + j].left = 0;
      grid->sites[i * grid->size + j].right = 0;
    }
  }
}

int count_connected_components(grid_t *grid) {
  int count = 0;
  for (int i = 0; i < grid->size; i++) {
    for (int j = 0; j < grid->size; j++) {
      if (!grid->sites[i * grid->size + j].top) continue;
      if (grid->sites[i * grid->size + j].bottom || grid->sites[i * grid->size + j].left || grid->sites[i * grid->size + j].right) continue;
      count++;
      dfs(grid, i, j);
    }
  }
  return count;
}

void dfs(grid_t *grid, int i, int j) {
  if (i < 0 || i >= grid->size || j < 0 || j >= grid->size) return;
  if (!grid->sites[i * grid->size + j].top) return;
  if (grid->sites[i * grid->size + j].bottom || grid->sites[i * grid->size + j].left || grid->sites[i * grid->size + j].right) return;
  grid->sites[i * grid->size + j].bottom = 1;
  grid->sites[i * grid->size + j].left = 1;
  grid->sites[i * grid->size + j].right = 1;
  dfs(grid, i - 1, j);
  dfs(grid, i + 1, j);
  dfs(grid, i, j - 1);
  dfs(grid, i, j + 1);
}

int main() {
  srand(time(NULL));
  grid_t *grid = create_grid(SIZE);
  generate_grid(grid);
  print_grid(grid);
  printf("Number of connected components: %d\n", count_connected_components(grid));
  destroy_grid(grid);
  return 0;
}