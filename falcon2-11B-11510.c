//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct maze_cell {
  int x;
  int y;
} maze_cell;

int main(int argc, char **argv) {
  // Generate a random maze
  srand(time(NULL));

  int width = 30;
  int height = 20;

  maze_cell maze[width][height];

  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      maze[i][j].x = i;
      maze[i][j].y = j;
    }
  }

  // Generate walls
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      if (i == 0 || j == 0 || i == width - 1 || j == height - 1) {
        maze[i][j].x = -1;
      }
    }
  }

  // Generate passages
  int start_x = rand() % width;
  int start_y = rand() % height;

  maze[start_x][start_y].x = -2;

  int end_x = start_x;
  int end_y = start_y;

  while (maze[end_x][end_y].x!= -1) {
    end_x = rand() % width;
    end_y = rand() % height;
  }

  maze[start_x][start_y].x = -3;
  maze[end_x][end_y].x = -4;

  for (int i = start_x; i!= end_x; i++) {
    for (int j = start_y; j!= end_y; j++) {
      if (maze[i][j].x == -3 || maze[i][j].x == -4) {
        maze[i][j].x = -2;
      }
    }
  }

  // Print the maze
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      if (maze[i][j].x == -1) {
        printf("#");
      } else if (maze[i][j].x == -2) {
        printf(".");
      } else if (maze[i][j].x == -3) {
        printf("*");
      } else if (maze[i][j].x == -4) {
        printf("*");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }

  return 0;
}