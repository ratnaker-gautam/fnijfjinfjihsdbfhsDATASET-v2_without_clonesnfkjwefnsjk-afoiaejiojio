//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: sophisticated
/*
 * A unique C Procedurally Generated Maze example program in a sophisticated style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 50
#define MAP_HEIGHT 50

// Maze generation algorithm
void generate_maze(char maze[MAP_HEIGHT][MAP_WIDTH]) {
  // Initialize the maze with walls
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  // Randomly remove walls to create paths
  for (int i = 0; i < MAP_HEIGHT * MAP_WIDTH * 0.2; i++) {
    int row = rand() % MAP_HEIGHT;
    int col = rand() % MAP_WIDTH;
    if (maze[row][col] == '#') {
      maze[row][col] = ' ';
    }
  }

  // Add starting and ending points
  maze[0][0] = 'S';
  maze[MAP_HEIGHT - 1][MAP_WIDTH - 1] = 'E';
}

// Print the maze to the console
void print_maze(char maze[MAP_HEIGHT][MAP_WIDTH]) {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the maze
  char maze[MAP_HEIGHT][MAP_WIDTH];

  // Generate the maze
  generate_maze(maze);

  // Print the maze to the console
  print_maze(maze);

  return 0;
}