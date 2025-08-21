//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the possible directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the type of the maze cell
typedef struct {
  int visited;
  int walls[4]; // North, East, South, West
} MazeCell;

// Create a new maze
MazeCell maze[MAZE_WIDTH][MAZE_HEIGHT];

// Initialize the maze
void init_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j].visited = 0;
      for (int k = 0; k < 4; k++) {
        maze[i][j].walls[k] = 1;
      }
    }
  }
}

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j].walls[NORTH]) {
        printf("+--");
      } else {
        printf("+  ");
      }
    }
    printf("+\n");
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j].walls[WEST]) {
        printf("|  ");
      } else {
        printf("   ");
      }
    }
    printf("|\n");
  }
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j].walls[SOUTH]) {
        printf("+--");
      } else {
        printf("+  ");
      }
    }
    printf("+\n");
  }
}

// Generate a maze using depth-first search
void generate_maze(int x, int y) {
  // Mark the current cell as visited
  maze[x][y].visited = 1;

  // Get a random direction
  int directions[4];
  for (int i = 0; i < 4; i++) {
    directions[i] = i;
  }
  for (int i = 0; i < 4; i++) {
    int j = rand() % (4 - i);
    int tmp = directions[i];
    directions[i] = directions[j];
    directions[j] = tmp;
  }

  // Try each direction in random order
  for (int i = 0; i < 4; i++) {
    int nx = x;
    int ny = y;
    switch (directions[i]) {
      case NORTH:
        ny--;
        break;
      case EAST:
        nx++;
        break;
      case SOUTH:
        ny++;
        break;
      case WEST:
        nx--;
        break;
    }

    // If the neighbor cell is not visited, break the wall between them
    if (!maze[nx][ny].visited) {
      maze[x][y].walls[directions[i]] = 0;
      maze[nx][ny].walls[(directions[i] + 2) % 4] = 0;
      generate_maze(nx, ny);
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the maze
  init_maze();

  // Generate the maze
  generate_maze(0, 0);

  // Print the maze
  print_maze();

  return 0;
}