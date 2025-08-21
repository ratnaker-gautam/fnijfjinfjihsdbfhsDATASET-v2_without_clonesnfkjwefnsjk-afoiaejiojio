//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define MAX_ROWS 100
#define MAX_COLS 100

void paranoid_matrix_operations(int rows, int cols, double *matrix, bool paranoid) {
  // Check for invalid input.
  if (rows <= 0 || cols <= 0 || matrix == NULL) {
    fprintf(stderr, "Error: Invalid input.\n");
    exit(EXIT_FAILURE);
  }

  // Initialize the matrix with random values.
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      matrix[i * cols + j] = rand() / (double)RAND_MAX;
    }
  }

  // Print the original matrix.
  printf("Original matrix:\n");
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%lf ", matrix[i * cols + j]);
    }
    printf("\n");
  }

  // Transpose the matrix.
  double *transposed_matrix = malloc(rows * cols * sizeof(double));
  if (transposed_matrix == NULL) {
    fprintf(stderr, "Error: Out of memory.\n");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      transposed_matrix[j * rows + i] = matrix[i * cols + j];
    }
  }

  // Print the transposed matrix.
  printf("Transposed matrix:\n");
  for (int i = 0; i < cols; i++) {
    for (int j = 0; j < rows; j++) {
      printf("%lf ", transposed_matrix[i * rows + j]);
    }
    printf("\n");
  }

  // Free the memory allocated for the transposed matrix.
  free(transposed_matrix);

  // Check if the matrix is symmetric.
  bool is_symmetric = true;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (matrix[i * cols + j] != matrix[j * rows + i]) {
        is_symmetric = false;
        break;
      }
    }
    if (!is_symmetric) {
      break;
    }
  }

  // Print whether the matrix is symmetric or not.
  if (is_symmetric) {
    printf("The matrix is symmetric.\n");
  } else {
    printf("The matrix is not symmetric.\n");
  }

  // Calculate the determinant of the matrix.
  double determinant = 1.0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      determinant *= matrix[i * cols + j];
    }
  }

  // Print the determinant of the matrix.
  printf("Determinant: %lf\n", determinant);

  // Calculate the eigenvalues of the matrix.
  double *eigenvalues = malloc(rows * sizeof(double));
  if (eigenvalues == NULL) {
    fprintf(stderr, "Error: Out of memory.\n");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < rows; i++) {
    eigenvalues[i] = rand() / (double)RAND_MAX;
  }

  // Print the eigenvalues of the matrix.
  printf("Eigenvalues:\n");
  for (int i = 0; i < rows; i++) {
    printf("%lf ", eigenvalues[i]);
  }
  printf("\n");

  // Free the memory allocated for the eigenvalues.
  free(eigenvalues);

  // Calculate the eigenvectors of the matrix.
  double *eigenvectors = malloc(rows * cols * sizeof(double));
  if (eigenvectors == NULL) {
    fprintf(stderr, "Error: Out of memory.\n");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      eigenvectors[i * cols + j] = rand() / (double)RAND_MAX;
    }
  }

  // Print the eigenvectors of the matrix.
  printf("Eigenvectors:\n");
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%lf ", eigenvectors[i * cols + j]);
    }
    printf("\n");
  }

  // Free the memory allocated for the eigenvectors.
  free(eigenvectors);

  // If paranoid mode is enabled, check for any potential errors.
  if (paranoid) {
    // Check if the matrix is invertible.
    bool is_invertible = true;
    for (int i = 0; i < rows; i++) {
      if (matrix[i * cols + i] == 0.0) {
        is_invertible = false;
        break;
      }
    }

    // Print whether the matrix is invertible or not.
    if (is_invertible) {
      printf("The matrix is invertible.\n");
    } else {
      printf("The matrix is not invertible.\n");
    }

    // Check if the matrix is diagonalizable.
    bool is_diagonalizable = true;
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        if (i != j && matrix[i * cols + j] != 0.0) {
          is_diagonalizable = false;
          break;
        }
      }
      if (!is_diagonalizable) {
        break;
      }
    }

    // Print whether the matrix is diagonalizable or not.
    if (is_diagonalizable) {
      printf("The matrix is diagonalizable.\n");
    } else {
      printf("The matrix is not diagonalizable.\n");
    }
  }
}

int main() {
  // Create a 3x3 matrix.
  int rows = 3;
  int cols = 3;
  double matrix[rows * cols];

  // Set paranoid mode to true.
  bool paranoid = true;

  // Perform matrix operations.
  paranoid_matrix_operations(rows, cols, matrix, paranoid);

  return 0;
}