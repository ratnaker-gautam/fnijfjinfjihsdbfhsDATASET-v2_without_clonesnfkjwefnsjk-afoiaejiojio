//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAZE_WIDTH 25
#define MAZE_HEIGHT 25

int maze[MAZE_WIDTH][MAZE_HEIGHT];

void draw_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void generate_maze() {
  // Initialize the maze with walls
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Randomly generate a path through the maze
  int current_x = 1;
  int current_y = 1;
  while (!(current_x == MAZE_WIDTH - 2 && current_y == MAZE_HEIGHT - 2)) {
    // Choose a random direction to move
    int direction = rand() % 4;

    // Move in the chosen direction
    switch (direction) {
      case 0: // North
        if (current_y > 1) {
          maze[current_y - 1][current_x] = 0;
          current_y--;
        }
        break;
      case 1: // East
        if (current_x < MAZE_WIDTH - 2) {
          maze[current_y][current_x + 1] = 0;
          current_x++;
        }
        break;
      case 2: // South
        if (current_y < MAZE_HEIGHT - 2) {
          maze[current_y + 1][current_x] = 0;
          current_y++;
        }
        break;
      case 3: // West
        if (current_x > 1) {
          maze[current_y][current_x - 1] = 0;
          current_x--;
        }
        break;
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the maze
  generate_maze();

  // Draw the maze
  draw_maze();

  return 0;
}