//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 25
#define MAZE_HEIGHT 25

int maze[MAZE_HEIGHT][MAZE_WIDTH];
int visited[MAZE_HEIGHT][MAZE_WIDTH];

void generateMaze() {
  // Initialize the maze and visited arrays
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = 1;
      visited[i][j] = 0;
    }
  }

  // Set the starting point
  int x = 0;
  int y = 0;

  // Generate the maze using a depth-first search algorithm
  while (1) {
    // Mark the current cell as visited
    visited[x][y] = 1;

    // Check if the current cell has any unvisited neighbors
    int unvisitedNeighbors = 0;
    if (x > 0 && !visited[x - 1][y]) unvisitedNeighbors++;
    if (y > 0 && !visited[x][y - 1]) unvisitedNeighbors++;
    if (x < MAZE_HEIGHT - 1 && !visited[x + 1][y]) unvisitedNeighbors++;
    if (y < MAZE_WIDTH - 1 && !visited[x][y + 1]) unvisitedNeighbors++;

    // If there are no unvisited neighbors, then backtrack
    if (unvisitedNeighbors == 0) {
      // Find the last visited cell
      while (!visited[x][y]) {
        x--;
        y--;
      }

      // If we have reached the starting point, then the maze is complete
      if (x == 0 && y == 0) {
        break;
      }
    } else {
      // Choose a random unvisited neighbor
      int neighbor = rand() % unvisitedNeighbors;

      // Move to the chosen neighbor
      if (neighbor == 0 && x > 0 && !visited[x - 1][y]) {
        x--;
        maze[x][y] = 0;
      } else if (neighbor == 1 && y > 0 && !visited[x][y - 1]) {
        y--;
        maze[x][y] = 0;
      } else if (neighbor == 2 && x < MAZE_HEIGHT - 1 && !visited[x + 1][y]) {
        x++;
        maze[x][y] = 0;
      } else if (neighbor == 3 && y < MAZE_WIDTH - 1 && !visited[x][y + 1]) {
        y++;
        maze[x][y] = 0;
      }
    }
  }
}

void printMaze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the maze
  generateMaze();

  // Print the maze
  printMaze();

  return 0;
}