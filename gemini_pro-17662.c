//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Symbols used for the maze
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

// The maze structure
char maze[HEIGHT][WIDTH];

// Function to generate a random number
int rand_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to create a new maze
void create_maze() {
  // Initialize the maze with walls
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = WALL;
    }
  }

  // Create a starting point
  int sx = rand_range(1, WIDTH - 2);
  int sy = rand_range(1, HEIGHT - 2);
  maze[sy][sx] = START;

  // Create an ending point
  int ex = rand_range(1, WIDTH - 2);
  int ey = rand_range(1, HEIGHT - 2);
  maze[ey][ex] = END;

  // Carve out the maze
  int visited[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      visited[i][j] = 0;
    }
  }

  visited[sy][sx] = 1;

  while (1) {
    // Find a random unvisited neighbor of a visited cell
    int x, y;
    do {
      x = rand_range(sx - 1, sx + 1);
      y = rand_range(sy - 1, sy + 1);
    } while (visited[y][x] || maze[y][x] == WALL);

    // Carve out the path to the neighbor
    if (x < sx) {
      maze[sy][sx - 1] = PATH;
    } else if (x > sx) {
      maze[sy][sx + 1] = PATH;
    } else if (y < sy) {
      maze[sy - 1][sx] = PATH;
    } else if (y > sy) {
      maze[sy + 1][sx] = PATH;
    }

    // Mark the neighbor as visited
    visited[y][x] = 1;

    // Update the starting point
    sx = x;
    sy = y;

    // Check if the ending point has been reached
    if (sx == ex && sy == ey) {
      break;
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the maze
  create_maze();

  // Print the maze
  print_maze();

  return 0;
}