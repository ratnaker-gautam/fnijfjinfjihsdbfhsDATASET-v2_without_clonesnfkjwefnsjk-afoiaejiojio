//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a macro to simplify string concatenation
#define STRCAT(a, b) strcat(a, b)

// Define a function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Define a function to calculate the binomial coefficient
int binomial(int n, int k) {
  return factorial(n) / (factorial(k) * factorial(n - k));
}

// Define a function to generate a Pascal's triangle
void pascal(int n) {
  int i, j;

  // Create a 2D array to store the triangle
  int triangle[n][n];

  // Initialize the triangle
  for (i = 0; i < n; i++) {
    for (j = 0; j < n; j++) {
      triangle[i][j] = 0;
    }
  }

  // Generate the triangle
  for (i = 0; i < n; i++) {
    for (j = 0; j <= i; j++) {
      triangle[i][j] = binomial(i, j);
    }
  }

  // Print the triangle
  for (i = 0; i < n; i++) {
    for (j = 0; j <= i; j++) {
      printf("%d ", triangle[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int n;

  // Get the number of rows to generate
  printf("Enter the number of rows: ");
  scanf("%d", &n);

  // Generate the Pascal's triangle
  pascal(n);

  return 0;
}