//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants and variables
const double PI = 3.14159;
const double E = 2.71828;
int main() {

  // Arithmetic operations on complex numbers
  double a = 2 + 3i;
  double b = 4 - 5i;
  double c = a + b;
  double d = a - b;
  double e = a * b;
  double f = a / b;

  // Print results
  printf("a + b = %f + %fi\n", c, sqrt(c * c + b * b));
  printf("a - b = %f - %fi\n", d, sqrt(d * d + b * b));
  printf("a * b = %f %fi\n", e, sqrt(e * e + b * b));
  printf("a / b = %f %fi\n", f, sqrt(f * f + b * b));

  // Arithmetic operations on matrices
  int m[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int n[3][3] = {{10, 11, 12}, {13, 14, 15}, {16, 17, 18}};
  int o[3][3];

  // Matrix addition
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      o[i][j] = m[i][j] + n[i][j];
    }
  }

  // Matrix subtraction
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      o[i][j] = m[i][j] - n[i][j];
    }
  }

  // Matrix multiplication
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      o[i][j] = m[i][j] * n[i][j];
    }
  }

  // Matrix division
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      o[i][j] = m[i][j] / n[i][j];
    }
  }

  // Print results
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d %d %d\n", o[i][j], m[i][j], n[i][j]);
    }
  }

  return 0;
}