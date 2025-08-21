//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10

typedef struct {
  int x;
  int y;
} point;

typedef struct {
  point start;
  point end;
} wall;

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create maze
  int maze[MAZE_SIZE][MAZE_SIZE];
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = 1;
    }
  }

  // Create walls
  int num_walls = MAZE_SIZE * MAZE_SIZE / 2;
  wall walls[num_walls];
  for (int i = 0; i < num_walls; i++) {
    walls[i].start.x = rand() % MAZE_SIZE;
    walls[i].start.y = rand() % MAZE_SIZE;
    walls[i].end.x = rand() % MAZE_SIZE;
    walls[i].end.y = rand() % MAZE_SIZE;
  }

  // Remove walls
  for (int i = 0; i < num_walls; i++) {
    if (walls[i].start.x == walls[i].end.x) {
      // Vertical wall
      for (int j = walls[i].start.y; j <= walls[i].end.y; j++) {
        maze[j][walls[i].start.x] = 0;
      }
    } else {
      // Horizontal wall
      for (int j = walls[i].start.x; j <= walls[i].end.x; j++) {
        maze[walls[i].start.y][j] = 0;
      }
    }
  }

  // Print maze
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }

  return 0;
}