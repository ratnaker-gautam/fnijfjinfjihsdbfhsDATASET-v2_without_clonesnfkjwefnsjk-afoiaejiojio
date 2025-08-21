//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 80
#define MAZE_HEIGHT 50

// The maze is represented as a 2D array of cells. Each cell can be either a wall or a path.
char maze[MAZE_WIDTH][MAZE_HEIGHT];

// The player's position in the maze.
int playerX = 1;
int playerY = 1;

// The goal position in the maze.
int goalX = MAZE_WIDTH - 2;
int goalY = MAZE_HEIGHT - 2;

// Function to generate a random maze.
void generateMaze() {
  // Initialize the maze to all walls.
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a stack to keep track of the cells that have been visited.
  int stack[MAZE_WIDTH * MAZE_HEIGHT];
  int top = 0;

  // Push the starting cell onto the stack.
  stack[top++] = playerX * MAZE_WIDTH + playerY;

  // While the stack is not empty, keep generating the maze.
  while (top > 0) {
    // Pop the top cell from the stack.
    int cell = stack[--top];

    // Get the x and y coordinates of the cell.
    int x = cell / MAZE_WIDTH;
    int y = cell % MAZE_WIDTH;

    // Mark the cell as a path.
    maze[x][y] = ' ';

    // Choose a random direction to move in.
    int directions[] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
      int index = rand() % 4;
      int direction = directions[index];

      // Move in the chosen direction.
      int newX = x;
      int newY = y;
      switch (direction) {
        case 0:
          newX--;
          break;
        case 1:
          newY++;
          break;
        case 2:
          newX++;
          break;
        case 3:
          newY--;
          break;
      }

      // If the new cell is a wall and has not been visited, push it onto the stack.
      if (maze[newX][newY] == '#' && (newX * MAZE_WIDTH + newY) != goalX * MAZE_WIDTH + goalY) {
        stack[top++] = newX * MAZE_WIDTH + newY;
      }
    }
  }
}

// Function to print the maze.
void printMaze() {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player in the maze.
void movePlayer(char direction) {
  switch (direction) {
    case 'w':
      if (playerY > 0 && maze[playerX][playerY - 1] != '#') {
        playerY--;
      }
      break;
    case 's':
      if (playerY < MAZE_HEIGHT - 1 && maze[playerX][playerY + 1] != '#') {
        playerY++;
      }
      break;
    case 'a':
      if (playerX > 0 && maze[playerX - 1][playerY] != '#') {
        playerX--;
      }
      break;
    case 'd':
      if (playerX < MAZE_WIDTH - 1 && maze[playerX + 1][playerY] != '#') {
        playerX++;
      }
      break;
  }
}

// Function to check if the player has reached the goal.
int checkGoal() {
  return playerX == goalX && playerY == goalY;
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate the maze.
  generateMaze();

  // Print the maze.
  printMaze();

  // Get the player's input.
  char direction;
  while (!checkGoal()) {
    printf("Enter a direction (w, s, a, d): ");
    scanf(" %c", &direction);

    // Move the player.
    movePlayer(direction);

    // Print the maze.
    printMaze();
  }

  // The player has reached the goal.
  printf("You win!\n");

  return 0;
}