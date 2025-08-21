//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define CHARS " .:-=+*#%@"

char grid[HEIGHT][WIDTH];
int neighbors[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

void count_neighbors() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      neighbors[i][j] = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH &&
              (k != 0 || l != 0) && grid[i + k][j + l] != ' ') {
            neighbors[i][j]++;
          }
        }
      }
    }
  }
}

void update_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (grid[i][j] == ' ' && neighbors[i][j] == 3) {
        grid[i][j] = CHARS[0];
      } else if (grid[i][j] != ' ' && (neighbors[i][j] < 2 || neighbors[i][j] > 3)) {
        grid[i][j] = ' ';
      }
    }
  }
}

void *run(void *arg) {
  while (1) {
    init_grid();
    print_grid();
    count_neighbors();
    update_grid();
    usleep(100000);
  }
  return NULL;
}

int main() {
  pthread_t thread;
  pthread_create(&thread, NULL, run, NULL);
  while (1) {
    usleep(100000);
  }
  return 0;
}