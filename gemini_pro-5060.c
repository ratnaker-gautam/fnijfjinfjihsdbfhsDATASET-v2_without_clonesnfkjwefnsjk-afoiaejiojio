//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The maze is represented as a 2D array of cells.
// Each cell can be either a wall or a path.
char maze[HEIGHT][WIDTH];

// The player's position in the maze.
int playerX, playerY;

// Function to initialize the maze.
void initMaze() {
  // Set all cells to walls.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a path from the start to the end of the maze.
  int x = 1, y = 1;
  while (x != WIDTH - 2 || y != HEIGHT - 2) {
    // Choose a random direction to move.
    int direction = rand() % 4;

    // Move in the chosen direction.
    switch (direction) {
      case 0:  // Up
        if (maze[y - 1][x] == '#') {
          maze[y - 1][x] = ' ';
          y--;
        }
        break;
      case 1:  // Right
        if (maze[y][x + 1] == '#') {
          maze[y][x + 1] = ' ';
          x++;
        }
        break;
      case 2:  // Down
        if (maze[y + 1][x] == '#') {
          maze[y + 1][x] = ' ';
          y++;
        }
        break;
      case 3:  // Left
        if (maze[y][x - 1] == '#') {
          maze[y][x - 1] = ' ';
          x--;
        }
        break;
    }
  }

  // Place the player at the start of the maze.
  playerX = 1;
  playerY = 1;
}

// Function to draw the maze.
void drawMaze() {
  // Clear the screen.
  system("clear");

  // Draw the maze.
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }

  // Draw the player.
  printf("Player: (%d, %d)\n", playerX, playerY);
}

// Function to handle player input.
void handleInput() {
  // Get the player's input.
  char input = getchar();

  // Move the player in the specified direction.
  switch (input) {
    case 'w':  // Up
      if (maze[playerY - 1][playerX] != '#') {
        playerY--;
      }
      break;
    case 'd':  // Right
      if (maze[playerY][playerX + 1] != '#') {
        playerX++;
      }
      break;
    case 's':  // Down
      if (maze[playerY + 1][playerX] != '#') {
        playerY++;
      }
      break;
    case 'a':  // Left
      if (maze[playerY][playerX - 1] != '#') {
        playerX--;
      }
      break;
  }
}

// Main function.
int main() {
  // Initialize the maze.
  initMaze();

  // Draw the maze.
  drawMaze();

  // Handle player input.
  while (1) {
    handleInput();
    drawMaze();

    // Check if the player has reached the end of the maze.
    if (playerX == WIDTH - 2 && playerY == HEIGHT - 2) {
      printf("You win!\n");
      break;
    }
  }

  return 0;
}