//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[WIDTH][HEIGHT];

void init_maze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = 1;
    }
  }
}

void print_maze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  init_maze();

  int x = 0;
  int y = 0;

  while (1) {
    // Pick a random direction to move
    int direction = rand() % 4;

    // Move in that direction
    switch (direction) {
      case 0:
        y--;
        break;
      case 1:
        y++;
        break;
      case 2:
        x--;
        break;
      case 3:
        x++;
        break;
    }

    // Check if we hit a wall
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || maze[x][y] == 1) {
      // If we hit a wall, turn around and go the other way
      switch (direction) {
        case 0:
          y++;
          break;
        case 1:
          y--;
          break;
        case 2:
          x++;
          break;
        case 3:
          x--;
          break;
      }
    } else {
      // If we didn't hit a wall, move to the new position
      maze[x][y] = 0;
    }

    // Check if we reached the end of the maze
    if (x == WIDTH - 1 && y == HEIGHT - 1) {
      break;
    }
  }

  // Print the maze
  print_maze();

  return 0;
}