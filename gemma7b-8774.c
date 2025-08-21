//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

#define EMPTY 0
#define WALL 1
#define PLAYER 2

typedef struct Cell {
  int x, y;
  int state;
} Cell;

Cell maze[MAZE_WIDTH][MAZE_HEIGHT];

void generateMaze() {
  int i, j;
  srand(time(NULL));

  for (i = 0; i < MAZE_WIDTH; i++) {
    for (j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j].state = EMPTY;
    }
  }

  for (i = 0; i < 10; i++) {
    int x = rand() % MAZE_WIDTH;
    int y = rand() % MAZE_HEIGHT;

    if (maze[x][y].state == EMPTY) {
      maze[x][y].state = WALL;
    }
  }

  maze[0][0].state = PLAYER;
}

void drawMaze() {
  int i, j;

  for (i = 0; i < MAZE_WIDTH; i++) {
    for (j = 0; j < MAZE_HEIGHT; j++) {
      switch (maze[i][j].state) {
        case EMPTY:
          printf(" ");
          break;
        case WALL:
          printf("#");
          break;
        case PLAYER:
          printf("P");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  generateMaze();
  drawMaze();

  return 0;
}