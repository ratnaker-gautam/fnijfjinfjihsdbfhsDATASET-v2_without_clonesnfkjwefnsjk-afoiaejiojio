//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// The maze itself
int maze[HEIGHT][WIDTH];

// The player's position
int playerX = 0;
int playerY = 0;

// Function to initialize the maze
void initMaze() {
  // Set all cells to be walls
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Create the entrance
  maze[0][0] = 0;

  // Create the exit
  maze[HEIGHT - 1][WIDTH - 1] = 0;
}

// Function to print the maze
void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

// Function to move the player
void movePlayer(int dx, int dy) {
  // Check if the move is valid
  if (maze[playerY + dy][playerX + dx] == 0) {
    // Move the player
    playerX += dx;
    playerY += dy;
  }
}

// Function to generate the maze
void generateMaze() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a stack to store the cells that have been visited
  int stack[WIDTH * HEIGHT];
  int top = 0;

  // Push the starting cell onto the stack
  stack[top++] = 0;

  // While the stack is not empty
  while (top > 0) {
    // Pop the top cell from the stack
    int cell = stack[--top];

    // Get the coordinates of the cell
    int x = cell % WIDTH;
    int y = cell / WIDTH;

    // Mark the cell as visited
    maze[y][x] = 0;

    // Get a list of the unvisited neighbors of the cell
    int neighbors[4];
    int numNeighbors = 0;
    if (y > 0 && maze[y - 1][x] == 1) {
      neighbors[numNeighbors++] = cell - WIDTH;
    }
    if (x < WIDTH - 1 && maze[y][x + 1] == 1) {
      neighbors[numNeighbors++] = cell + 1;
    }
    if (y < HEIGHT - 1 && maze[y + 1][x] == 1) {
      neighbors[numNeighbors++] = cell + WIDTH;
    }
    if (x > 0 && maze[y][x - 1] == 1) {
      neighbors[numNeighbors++] = cell - 1;
    }

    // If there are any unvisited neighbors, push one of them onto the stack
    if (numNeighbors > 0) {
      int nextCell = neighbors[rand() % numNeighbors];
      stack[top++] = nextCell;
    }
  }
}

int main() {
  // Initialize the maze
  initMaze();

  // Generate the maze
  generateMaze();

  // Print the maze
  printMaze();

  // Move the player
  movePlayer(1, 0);

  // Print the maze again
  printMaze();

  return 0;
}