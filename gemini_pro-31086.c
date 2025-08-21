//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 80
#define HEIGHT 25

// Maze data structure
typedef struct {
  int x, y;
  char c;
} Cell;

// Function prototypes
void generateMaze(Cell maze[][WIDTH]);
void printMaze(Cell maze[][WIDTH]);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the maze
  Cell maze[HEIGHT][WIDTH];
  generateMaze(maze);

  // Print the maze
  printMaze(maze);

  return 0;
}

// Function to generate a maze
void generateMaze(Cell maze[][WIDTH]) {
  // Initialize the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j].x = i;
      maze[i][j].y = j;
      maze[i][j].c = '#';
    }
  }

  // Create the starting point
  maze[0][0].c = 'S';

  // Create the ending point
  maze[HEIGHT - 1][WIDTH - 1].c = 'E';

  // Generate the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // If the cell is not visited, visit it
      if (maze[i][j].c == '#') {
        // Choose a random direction
        int direction = rand() % 4;

        // Move in the chosen direction
        switch (direction) {
          case 0:  // Up
            if (i > 0 && maze[i - 1][j].c == '#') {
              maze[i][j].c = ' ';
              maze[i - 1][j].c = ' ';
            }
            break;
          case 1:  // Right
            if (j < WIDTH - 1 && maze[i][j + 1].c == '#') {
              maze[i][j].c = ' ';
              maze[i][j + 1].c = ' ';
            }
            break;
          case 2:  // Down
            if (i < HEIGHT - 1 && maze[i + 1][j].c == '#') {
              maze[i][j].c = ' ';
              maze[i + 1][j].c = ' ';
            }
            break;
          case 3:  // Left
            if (j > 0 && maze[i][j - 1].c == '#') {
              maze[i][j].c = ' ';
              maze[i][j - 1].c = ' ';
            }
            break;
        }
      }
    }
  }
}

// Function to print the maze
void printMaze(Cell maze[][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j].c);
    }
    printf("\n");
  }
}