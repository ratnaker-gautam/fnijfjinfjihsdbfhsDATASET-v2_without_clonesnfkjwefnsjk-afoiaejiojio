//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Romeo and Juliet style maze generation
int main() {
  // Set up the random number generator
  srand(time(NULL));

  // Define the size of the maze
  int width = 10;
  int height = 10;

  // Create the maze
  char maze[width][height];

  // Initialize the maze to all walls
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      maze[i][j] = '#';
    }
  }

  // Create the start and end points of the maze
  int startX = 0;
  int startY = 0;
  int endX = width - 1;
  int endY = height - 1;

  // Carve out the maze
  while (startX != endX || startY != endY) {
    // Choose a random direction to move in
    int direction = rand() % 4;

    // Move in the chosen direction
    switch (direction) {
      case 0:  // Up
        if (startY > 0 && maze[startX][startY - 1] == '#') {
          maze[startX][startY - 1] = ' ';
          startY -= 1;
        }
        break;
      case 1:  // Right
        if (startX < width - 1 && maze[startX + 1][startY] == '#') {
          maze[startX + 1][startY] = ' ';
          startX += 1;
        }
        break;
      case 2:  // Down
        if (startY < height - 1 && maze[startX][startY + 1] == '#') {
          maze[startX][startY + 1] = ' ';
          startY += 1;
        }
        break;
      case 3:  // Left
        if (startX > 0 && maze[startX - 1][startY] == '#') {
          maze[startX - 1][startY] = ' ';
          startX -= 1;
        }
        break;
    }
  }

  // Print the maze
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }

  return 0;
}