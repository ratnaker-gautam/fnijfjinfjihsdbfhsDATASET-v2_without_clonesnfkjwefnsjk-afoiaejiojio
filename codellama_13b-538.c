//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 10

bool maze[ROWS][COLS];

void generate_maze(void) {
  int i, j, k;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      maze[i][j] = false;
    }
  }

  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (maze[i][j]) {
        continue;
      }
      if (rand() % 2 == 0) {
        maze[i][j] = true;
      }
    }
  }
}

void print_maze(void) {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (maze[i][j]) {
        printf("X");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main(void) {
  srand(time(NULL));
  generate_maze();
  print_maze();
  return 0;
}