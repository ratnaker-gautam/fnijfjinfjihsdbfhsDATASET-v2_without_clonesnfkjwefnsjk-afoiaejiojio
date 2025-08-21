//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// The maze
char maze[10][10] = {
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
  {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// The player's position
int playerX = 1;
int playerY = 1;

// The goal position
int goalX = 9;
int goalY = 9;

// The path to the goal
char path[100];
int pathLength = 0;

// Function to print the maze
void printMaze() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player
void movePlayer(char direction) {
  switch (direction) {
    case 'n':
      if (maze[playerX - 1][playerY] != '#') {
        playerX--;
      }
      break;
    case 's':
      if (maze[playerX + 1][playerY] != '#') {
        playerX++;
      }
      break;
    case 'w':
      if (maze[playerX][playerY - 1] != '#') {
        playerY--;
      }
      break;
    case 'e':
      if (maze[playerX][playerY + 1] != '#') {
        playerY++;
      }
      break;
  }
}

// Function to check if the player has reached the goal
int hasReachedGoal() {
  return playerX == goalX && playerY == goalY;
}

// Function to find a path to the goal
int findPath() {
  // Base case: the player has reached the goal
  if (hasReachedGoal()) {
    return 1;
  }

  // Recursive case: try all possible moves
  for (char direction = 'n'; direction <= 'e'; direction++) {
    // Move the player
    movePlayer(direction);

    // Add the move to the path
    path[pathLength++] = direction;

    // Check if the move led to the goal
    if (findPath()) {
      return 1;
    }

    // Remove the move from the path
    pathLength--;

    // Move the player back
    movePlayer(direction == 'n' ? 's' : direction == 's' ? 'n' : direction == 'w' ? 'e' : 'w');
  }

  // No path was found
  return 0;
}

// Main function
int main() {
  // Print the maze
  printMaze();

  // Find a path to the goal
  if (findPath()) {
    // Print the path
    printf("Path to the goal: ");
    for (int i = 0; i < pathLength; i++) {
      printf("%c", path[i]);
    }
    printf("\n");
  } else {
    printf("No path to the goal was found.\n");
  }

  return 0;
}