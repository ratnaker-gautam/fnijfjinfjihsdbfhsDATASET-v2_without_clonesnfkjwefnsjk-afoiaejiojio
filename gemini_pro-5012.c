//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

int maze[MAX_SIZE][MAX_SIZE];
int visited[MAX_SIZE][MAX_SIZE];
int solution[MAX_SIZE][MAX_SIZE];

void generate_maze(int size) {
  // Initialize the maze
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      maze[i][j] = 1; // 1 represents a wall
      visited[i][j] = 0;
      solution[i][j] = 0;
    }
  }

  // Set the starting point
  int start_x = 0;
  int start_y = 0;
  visited[start_x][start_y] = 1;
  solution[start_x][start_y] = 1;

  // Generate the maze using a recursive backtracking algorithm
  generate_maze_helper(start_x, start_y, size);
}

void generate_maze_helper(int x, int y, int size) {
  // Check if we have reached the end of the maze
  if (x == size - 1 && y == size - 1) {
    return;
  }

  // Choose a random direction to explore
  int directions[4] = {0, 1, 2, 3};
  for (int i = 0; i < 4; i++) {
    int index = rand() % 4;
    int temp = directions[i];
    directions[i] = directions[index];
    directions[index] = temp;
  }

  // Try each direction in random order
  for (int i = 0; i < 4; i++) {
    int direction = directions[i];
    int new_x = x;
    int new_y = y;

    // Move in the chosen direction
    switch (direction) {
      case 0:
        new_y--;
        break;
      case 1:
        new_x++;
        break;
      case 2:
        new_y++;
        break;
      case 3:
        new_x--;
        break;
    }

    // Check if the new position is valid
    if (new_x >= 0 && new_x < size && new_y >= 0 && new_y < size && !visited[new_x][new_y]) {
      // Mark the new position as visited
      visited[new_x][new_y] = 1;
      solution[new_x][new_y] = 1;

      // Recursively generate the maze from the new position
      generate_maze_helper(new_x, new_y, size);
    }
  }
}

void print_maze(int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (maze[i][j] == 1) {
        printf("#"); // Print a wall
      } else {
        printf(" "); // Print a space
      }
    }
    printf("\n");
  }
}

void print_solution(int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (solution[i][j] == 1) {
        printf("."); // Print a dot
      } else {
        printf(" "); // Print a space
      }
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a maze of size 10
  generate_maze(10);

  // Print the maze
  printf("Maze:\n");
  print_maze(10);

  // Print the solution
  printf("\nSolution:\n");
  print_solution(10);

  return 0;
}