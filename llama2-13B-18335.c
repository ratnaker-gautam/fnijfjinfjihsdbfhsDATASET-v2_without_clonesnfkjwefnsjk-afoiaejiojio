//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: mathematical
// Gaussian Elimination Example

#include <stdio.h>
#include <stdlib.h>

// Function to perform Gaussian Elimination
void gaussianElimination(float *A, int n) {
  int i, j, k;
  float *B, *C, *D;
  float b, c, d;

  // Create a temporary matrix B
  B = (float *)malloc(n * n * sizeof(float));
  for (i = 0; i < n; i++) {
    for (j = 0; j < n; j++) {
      B[i * n + j] = A[i * n + j];
    }
  }

  // Perform row operations
  for (i = 0; i < n - 1; i++) {
    // Find the largest element in the i-th row
    j = i;
    for (k = i + 1; k < n; k++) {
      if (fabs(B[k * n + i]) > fabs(B[j * n + i])) {
        j = k;
      }
    }

    // Perform row operation
    if (j != i) {
      b = B[j * n + i];
      B[j * n + i] = B[i * n + j];
      B[i * n + j] = b;
    }
  }

  // Find the solution
  for (i = 0; i < n; i++) {
    c = B[i * n + n - 1];
    D = B + i * n;
    for (j = 0; j < n - 1; j++) {
      d = B[j * n + i];
      D[j] = d - c * B[j * n + n - 1] / B[i * n + j];
    }
  }

  // Print the solution
  for (i = 0; i < n; i++) {
    printf("%.2f ", D[i]);
  }
  printf("\n");

  // Free memory
  free(B);
}

int main() {
  int n;
  float A[n][n];

  // Read the matrix from the user
  printf("Enter the matrix size (n): ");
  scanf("%d", &n);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      printf("A[%d][%d]: ", i, j);
      scanf("%f", &A[i][j]);
    }
  }

  // Perform Gaussian Elimination
  gaussianElimination(A, n);

  return 0;
}