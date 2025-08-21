//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

#define WALL 1
#define EMPTY 0

#define PLAYER_START_X 5
#define PLAYER_START_Y 5

int maze[MAZE_HEIGHT][MAZE_WIDTH];

void generateMaze() {
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      maze[y][x] = EMPTY;
    }
  }

  // Create walls
  maze[0][0] = WALL;
  maze[0][1] = WALL;
  maze[0][2] = WALL;
  maze[1][0] = WALL;
  maze[1][2] = WALL;
  maze[2][0] = WALL;
  maze[2][1] = WALL;
  maze[2][2] = WALL;

  // Create the main passage
  maze[3][3] = EMPTY;
  maze[3][4] = EMPTY;
  maze[3][5] = EMPTY;
  maze[4][3] = EMPTY;
  maze[4][4] = EMPTY;
  maze[4][5] = EMPTY;
  maze[5][3] = EMPTY;
  maze[5][4] = EMPTY;
  maze[5][5] = EMPTY;

  // Add some dead ends
  maze[6][6] = WALL;
  maze[7][7] = WALL;
  maze[10][10] = WALL;
  maze[12][12] = WALL;
}

void drawMaze() {
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      if (maze[y][x] == WALL) {
        printf("#");
      } else {
        printf(".");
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