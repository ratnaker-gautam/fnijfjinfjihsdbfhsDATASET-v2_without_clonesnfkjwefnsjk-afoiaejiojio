//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

int main() {
  int matrix[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int i, j;

  // Print the original matrix
  printf("Original matrix:\n");
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }

  // Shift the matrix to the right
  int temp_matrix[3][3];
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      temp_matrix[i][j] = matrix[i][j];
    }
  }

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      matrix[i][j] = temp_matrix[i][(j + 1) % 3];
    }
  }

  // Print the shifted matrix
  printf("\nShifted matrix to the right:\n");
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }

  // Shift the matrix to the left
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      temp_matrix[i][j] = matrix[i][j];
    }
  }

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      matrix[i][j] = temp_matrix[i][(j - 1 + 3) % 3];
    }
  }

  // Print the shifted matrix
  printf("\nShifted matrix to the left:\n");
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }

  // Shift the matrix up
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      temp_matrix[i][j] = matrix[i][j];
    }
  }

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      matrix[i][j] = temp_matrix[(i - 1 + 3) % 3][j];
    }
  }

  // Print the shifted matrix
  printf("\nShifted matrix up:\n");
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }

  // Shift the matrix down
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      temp_matrix[i][j] = matrix[i][j];
    }
  }

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      matrix[i][j] = temp_matrix[(i + 1) % 3][j];
    }
  }

  // Print the shifted matrix
  printf("\nShifted matrix down:\n");
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }

  return 0;
}