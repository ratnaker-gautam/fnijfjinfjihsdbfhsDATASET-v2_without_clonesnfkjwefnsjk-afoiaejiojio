//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// The maze is represented as a 2D array of cells.
// Each cell can be either a wall or a path.
char maze[HEIGHT][WIDTH];

// The player's position in the maze.
int playerX, playerY;

// The exit's position in the maze.
int exitX, exitY;

// Function to initialize the maze.
void initMaze() {
  // Set all cells to walls.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a path from the player to the exit.
  playerX = 1;
  playerY = 1;
  exitX = WIDTH - 2;
  exitY = HEIGHT - 2;
  maze[playerY][playerX] = ' ';
  maze[exitY][exitX] = 'E';

  // Carve out the rest of the maze.
  for (int i = 1; i < HEIGHT - 1; i++) {
    for (int j = 1; j < WIDTH - 1; j++) {
      if (rand() % 2 == 0) {
        maze[i][j] = ' ';
      }
    }
  }
}

// Function to print the maze.
void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player.
void movePlayer(char direction) {
  switch (direction) {
    case 'w':
      if (maze[playerY - 1][playerX] != '#') {
        playerY--;
      }
      break;
    case 'a':
      if (maze[playerY][playerX - 1] != '#') {
        playerX--;
      }
      break;
    case 's':
      if (maze[playerY + 1][playerX] != '#') {
        playerY++;
      }
      break;
    case 'd':
      if (maze[playerY][playerX + 1] != '#') {
        playerX++;
      }
      break;
  }
}

// Function to check if the player has reached the exit.
int reachedExit() {
  return playerX == exitX && playerY == exitY;
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Initialize the maze.
  initMaze();

  // Print the maze.
  printMaze();

  // Get the player's input.
  char direction;
  while (!reachedExit()) {
    printf("Enter a direction (w, a, s, d): ");
    scanf(" %c", &direction);
    movePlayer(direction);
    printMaze();
  }

  // The player has reached the exit.
  printf("Congratulations! You have reached the exit.\n");

  return 0;
}