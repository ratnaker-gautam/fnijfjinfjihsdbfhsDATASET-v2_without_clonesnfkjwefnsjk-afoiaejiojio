//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: scientific
// Program to perform various matrix operations in C

#include <stdio.h>
#include <stdlib.h>

// Function to add two matrices
void add(int m1[][3], int m2[][3], int sum[][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      sum[i][j] = m1[i][j] + m2[i][j];
    }
  }
}

// Function to subtract two matrices
void subtract(int m1[][3], int m2[][3], int diff[][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      diff[i][j] = m1[i][j] - m2[i][j];
    }
  }
}

// Function to multiply two matrices
void multiply(int m1[][3], int m2[][3], int prod[][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      prod[i][j] = 0;
      for (int k = 0; k < 3; k++) {
        prod[i][j] += m1[i][k] * m2[k][j];
      }
    }
  }
}

// Function to transpose a matrix
void transpose(int m[][3], int t[][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      t[i][j] = m[j][i];
    }
  }
}

// Function to find the determinant of a matrix
double determinant(int m[][3]) {
  double det = 0;
  if (m[0][0] == 0) {
    det = 0;
  } else {
    det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
          m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
          m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
  }
  return det;
}

// Function to find the inverse of a matrix
void inverse(int m[][3], int inv[][3]) {
  double det = determinant(m);
  if (det == 0) {
    printf("Matrix is singular, no inverse exists.");
  } else {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        inv[i][j] = m[i][j] / det;
      }
    }
  }
}

int main() {
  int m1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int m2[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int m3[3][3];
  int m4[3][3];
  int m5[3][3];
  int m6[3][3];

  // Add two matrices
  add(m1, m2, m3);

  // Subtract two matrices
  subtract(m1, m2, m4);

  // Multiply two matrices
  multiply(m1, m2, m5);

  // Transpose a matrix
  transpose(m1, m6);

  // Find the determinant of a matrix
  double det = determinant(m1);
  printf("Determinant of m1: %f\n", det);

  // Find the inverse of a matrix
  inverse(m1, m6);

  return 0;
}