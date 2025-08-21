//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
// Procedurally Generated Maze in a Funny Style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_MAZE_SIZE 100
#define MAX_PATH_LENGTH 50

typedef struct {
  int x;
  int y;
} Coordinate;

Coordinate maze[MAX_MAZE_SIZE][MAX_MAZE_SIZE];

void generateMaze() {
  srand(time(NULL));
  int i, j, k;
  for (i = 0; i < MAX_MAZE_SIZE; i++) {
    for (j = 0; j < MAX_MAZE_SIZE; j++) {
      maze[i][j].x = rand() % 2;
      maze[i][j].y = rand() % 2;
    }
  }
}

void printMaze() {
  int i, j;
  for (i = 0; i < MAX_MAZE_SIZE; i++) {
    for (j = 0; j < MAX_MAZE_SIZE; j++) {
      if (maze[i][j].x == 0 && maze[i][j].y == 0) {
        printf(" _");
      } else if (maze[i][j].x == 0 && maze[i][j].y == 1) {
        printf("|");
      } else if (maze[i][j].x == 1 && maze[i][j].y == 0) {
        printf("-");
      } else if (maze[i][j].x == 1 && maze[i][j].y == 1) {
        printf("+");
      }
    }
    printf("\n");
  }
}

int main() {
  generateMaze();
  printMaze();
  return 0;
}