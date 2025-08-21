//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rows and columns in the matrix
#define ROWS 10
#define COLUMNS 10

// Define the maximum value for each element in the matrix
#define MAX_VALUE 100

// Generate a random matrix
void generate_matrix(int matrix[ROWS][COLUMNS]) {
  srand(time(NULL));
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      matrix[i][j] = rand() % MAX_VALUE;
    }
  }
}

// Print the matrix
void print_matrix(int matrix[ROWS][COLUMNS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

// Find the maximum value in the matrix
int find_max(int matrix[ROWS][COLUMNS]) {
  int max = matrix[0][0];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      if (matrix[i][j] > max) {
        max = matrix[i][j];
      }
    }
  }
  return max;
}

// Find the minimum value in the matrix
int find_min(int matrix[ROWS][COLUMNS]) {
  int min = matrix[0][0];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      if (matrix[i][j] < min) {
        min = matrix[i][j];
      }
    }
  }
  return min;
}

// Find the average value in the matrix
double find_average(int matrix[ROWS][COLUMNS]) {
  double sum = 0;
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      sum += matrix[i][j];
    }
  }
  return sum / (ROWS * COLUMNS);
}

// Main function
int main() {
  // Declare the matrix
  int matrix[ROWS][COLUMNS];

  // Generate the matrix
  generate_matrix(matrix);

  // Print the matrix
  printf("Generated matrix:\n");
  print_matrix(matrix);

  // Find the maximum value in the matrix
  int max = find_max(matrix);
  printf("Maximum value: %d\n", max);

  // Find the minimum value in the matrix
  int min = find_min(matrix);
  printf("Minimum value: %d\n", min);

  // Find the average value in the matrix
  double average = find_average(matrix);
  printf("Average value: %.2f\n", average);

  return 0;
}