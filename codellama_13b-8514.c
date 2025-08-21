//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: relaxed
void main() {
  int matrix[3][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
  };

  // Print the matrix
  printf("Matrix:\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }

  // Add a scalar to the matrix
  int scalar = 10;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      matrix[i][j] += scalar;
    }
  }

  // Print the matrix again
  printf("Matrix after adding a scalar:\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }

  // Multiply the matrix by a scalar
  scalar = 2;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      matrix[i][j] *= scalar;
    }
  }

  // Print the matrix again
  printf("Matrix after multiplying by a scalar:\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }

  // Transpose the matrix
  int temp;
  for (int i = 0; i < 3; i++) {
    for (int j = i + 1; j < 3; j++) {
      temp = matrix[i][j];
      matrix[i][j] = matrix[j][i];
      matrix[j][i] = temp;
    }
  }

  // Print the matrix again
  printf("Matrix after transposing:\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}