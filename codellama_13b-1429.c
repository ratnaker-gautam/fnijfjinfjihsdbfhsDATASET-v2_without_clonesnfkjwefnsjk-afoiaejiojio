//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: artistic
// Generate a procedurally generated maze in an artistic style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 100
#define MAZE_WIDTH 100
#define MAZE_HEIGHT 100
#define MAZE_WALL_PROBABILITY 0.7

int maze[MAZE_SIZE][MAZE_SIZE] = {0};

void init_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = 0;
    }
  }
}

void generate_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      if (rand() < RAND_MAX * MAZE_WALL_PROBABILITY) {
        maze[i][j] = 1;
      }
    }
  }
}

void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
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
  srand(time(0));
  init_maze();
  generate_maze();
  print_maze();
  return 0;
}