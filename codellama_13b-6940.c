//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: puzzling
// Unique C Matrix Operations Puzzle
#include <stdio.h>
#include <stdlib.h>

int main() {
  int matrix[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int row, col, temp;

  // Rotate matrix by 90 degrees clockwise
  for (row = 0; row < 3; row++) {
    for (col = row; col < 3; col++) {
      temp = matrix[row][col];
      matrix[row][col] = matrix[col][row];
      matrix[col][row] = temp;
    }
  }

  // Transpose matrix
  for (row = 0; row < 3; row++) {
    for (col = 0; col < row; col++) {
      temp = matrix[row][col];
      matrix[row][col] = matrix[col][row];
      matrix[col][row] = temp;
    }
  }

  // Flip matrix vertically
  for (row = 0; row < 3; row++) {
    for (col = 0; col < 3; col++) {
      matrix[row][col] = 10 - matrix[row][col];
    }
  }

  // Flip matrix horizontally
  for (row = 0; row < 3; row++) {
    for (col = 0; col < 3; col++) {
      matrix[row][col] = 10 - matrix[row][col];
    }
  }

  // Print matrix
  for (row = 0; row < 3; row++) {
    for (col = 0; col < 3; col++) {
      printf("%d ", matrix[row][col]);
    }
    printf("\n");
  }

  return 0;
}