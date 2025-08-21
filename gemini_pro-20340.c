//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define WIDTH 10
#define HEIGHT 10

// Define the possible directions
enum direction {
  NORTH,
  EAST,
  SOUTH,
  WEST
};

// Define the cell structure
struct cell {
  int visited;
  int walls[4]; // 0 = north, 1 = east, 2 = south, 3 = west
};

// Define the maze structure
struct maze {
  struct cell cells[WIDTH][HEIGHT];
};

// Function to initialize the maze
void init_maze(struct maze *maze) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze->cells[i][j].visited = 0;
      for (int k = 0; k < 4; k++) {
        maze->cells[i][j].walls[k] = 1;
      }
    }
  }
}

// Function to print the maze
void print_maze(struct maze *maze) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze->cells[i][j].walls[0]) {
        printf("+---+");
      } else {
        printf("+   +");
      }
    }
    printf("\n");
    for (int j = 0; j < HEIGHT; j++) {
      if (maze->cells[i][j].walls[3]) {
        printf("|   |");
      } else {
        printf("    ");
      }
    }
    printf("\n");
  }
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze->cells[i][j].walls[2]) {
        printf("+---+");
      } else {
        printf("+   +");
      }
    }
    printf("\n");
  }
}

// Recursive function to generate the maze
void generate_maze(struct maze *maze, int x, int y) {
  // Mark the current cell as visited
  maze->cells[x][y].visited = 1;

  // Create an array of possible directions
  enum direction directions[] = {NORTH, EAST, SOUTH, WEST};

  // Shuffle the array of possible directions
  for (int i = 0; i < 4; i++) {
    int r = rand() % 4;
    enum direction temp = directions[i];
    directions[i] = directions[r];
    directions[r] = temp;
  }

  // Iterate over the array of possible directions
  for (int i = 0; i < 4; i++) {
    // Get the next direction
    enum direction direction = directions[i];

    // Get the next cell in the given direction
    int next_x = x;
    int next_y = y;
    switch (direction) {
      case NORTH:
        next_y--;
        break;
      case EAST:
        next_x++;
        break;
      case SOUTH:
        next_y++;
        break;
      case WEST:
        next_x--;
        break;
    }

    // If the next cell is within the bounds of the maze and has not been visited
    if (next_x >= 0 && next_x < WIDTH && next_y >= 0 && next_y < HEIGHT && !maze->cells[next_x][next_y].visited) {
      // Remove the wall between the current cell and the next cell
      switch (direction) {
        case NORTH:
          maze->cells[x][y].walls[0] = 0;
          maze->cells[next_x][next_y].walls[2] = 0;
          break;
        case EAST:
          maze->cells[x][y].walls[1] = 0;
          maze->cells[next_x][next_y].walls[3] = 0;
          break;
        case SOUTH:
          maze->cells[x][y].walls[2] = 0;
          maze->cells[next_x][next_y].walls[0] = 0;
          break;
        case WEST:
          maze->cells[x][y].walls[3] = 0;
          maze->cells[next_x][next_y].walls[1] = 0;
          break;
      }

      // Recursively generate the maze from the next cell
      generate_maze(maze, next_x, next_y);
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a new maze
  struct maze maze;

  // Initialize the maze
  init_maze(&maze);

  // Generate the maze
  generate_maze(&maze, 0, 0);

  // Print the maze
  print_maze(&maze);

  return 0;
}