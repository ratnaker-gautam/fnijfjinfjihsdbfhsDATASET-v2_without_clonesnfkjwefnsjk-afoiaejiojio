//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

void generate_maze(char maze[MAP_WIDTH][MAP_HEIGHT]);
void print_maze(char maze[MAP_WIDTH][MAP_HEIGHT]);

int main() {
  char maze[MAP_WIDTH][MAP_HEIGHT];
  srand(time(NULL));
  generate_maze(maze);
  print_maze(maze);
  return 0;
}

void generate_maze(char maze[MAP_WIDTH][MAP_HEIGHT]) {
  int i, j;
  for (i = 0; i < MAP_WIDTH; i++) {
    for (j = 0; j < MAP_HEIGHT; j++) {
      if (i == 0 || j == 0 || i == MAP_WIDTH - 1 || j == MAP_HEIGHT - 1) {
        maze[i][j] = '#';
      } else {
        maze[i][j] = ' ';
      }
    }
  }

  for (i = 0; i < MAP_WIDTH; i++) {
    for (j = 0; j < MAP_HEIGHT; j++) {
      if (maze[i][j] == ' ') {
        if (rand() % 2 == 0) {
          maze[i][j] = ' ';
        } else {
          maze[i][j] = '#';
        }
      }
    }
  }
}

void print_maze(char maze[MAP_WIDTH][MAP_HEIGHT]) {
  int i, j;
  for (i = 0; i < MAP_WIDTH; i++) {
    for (j = 0; j < MAP_HEIGHT; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}