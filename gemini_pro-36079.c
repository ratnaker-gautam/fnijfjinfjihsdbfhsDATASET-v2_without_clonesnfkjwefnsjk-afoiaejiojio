//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // Maze size

int maze[N][N];

// Function to generate a random maze
void generateMaze() {
  // Initialize maze
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      maze[i][j] = 0;
    }
  }

  // Create walls
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (rand() % 2 == 0) {
        maze[i][j] |= 1; // Set north wall
      }
      if (rand() % 2 == 0) {
        maze[i][j] |= 2; // Set east wall
      }
      if (rand() % 2 == 0) {
        maze[i][j] |= 4; // Set south wall
      }
      if (rand() % 2 == 0) {
        maze[i][j] |= 8; // Set west wall
      }
    }
  }

  // Create entrance and exit
  maze[0][0] &= ~1; // Clear north wall of entrance
  maze[N - 1][N - 1] &= ~4; // Clear south wall of exit
}

// Function to print the maze
void printMaze() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      // Print north wall
      if (maze[i][j] & 1) {
        printf("+---");
      } else {
        printf("+   ");
      }
    }
    printf("+\n");

    // Print east wall and cell
    for (int j = 0; j < N; j++) {
      // Print east wall
      if (maze[i][j] & 2) {
        printf("|   ");
      } else {
        printf("    ");
      }

      // Print cell
      if (maze[i][j] & 4) {
        printf("   +\n");
      } else {
        printf("    \n");
      }
    }
  }
}

// Main function
int main() {
  // Initialize random seed
  srand(time(NULL));

  // Generate maze
  generateMaze();

  // Print maze
  printMaze();

  return 0;
}