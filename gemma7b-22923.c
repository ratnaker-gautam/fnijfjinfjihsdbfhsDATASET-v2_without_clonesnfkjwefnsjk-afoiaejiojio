//Gemma-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: puzzling
#include <stdlib.h>
#include <time.h>

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a 2D array of integers to represent the maze
  int **maze = NULL;
  int rows, cols;
  printf("Enter the number of rows: ");
  scanf("%d", &rows);
  printf("Enter the number of columns: ");
  scanf("%d", &cols);
  maze = malloc(rows * cols * sizeof(int));
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      maze[r][c] = 0;
    }
  }

  // Generate the maze
  generate_maze(maze, rows, cols);

  // Print the maze
  print_maze(maze, rows, cols);

  return 0;
}

void generate_maze(int **maze, int rows, int cols) {
  // Calculate the number of walls to generate
  int num_walls = rows * cols / 2;

  // Generate the walls randomly
  for (int i = 0; i < num_walls; i++) {
    int row = rand() % rows;
    int col = rand() % cols;
    maze[row][col] = 1;
  }
}

void print_maze(int **maze, int rows, int cols) {
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      printf("%d ", maze[r][c]);
    }
    printf("\n");
  }
}