//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: energetic
// Energetic C Matrix Operations Example Program
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define MAX_NUM 100

// Function to generate a random matrix
void generate_matrix(int arr[MAX_SIZE][MAX_SIZE], int size) {
  srand(time(NULL));
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      arr[i][j] = rand() % MAX_NUM;
    }
  }
}

// Function to display a matrix
void display_matrix(int arr[MAX_SIZE][MAX_SIZE], int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf("%d ", arr[i][j]);
    }
    printf("\n");
  }
}

// Function to add two matrices
void add_matrices(int arr1[MAX_SIZE][MAX_SIZE], int arr2[MAX_SIZE][MAX_SIZE], int size) {
  int sum[MAX_SIZE][MAX_SIZE];
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      sum[i][j] = arr1[i][j] + arr2[i][j];
    }
  }
  display_matrix(sum, size);
}

// Function to multiply two matrices
void multiply_matrices(int arr1[MAX_SIZE][MAX_SIZE], int arr2[MAX_SIZE][MAX_SIZE], int size) {
  int product[MAX_SIZE][MAX_SIZE];
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      product[i][j] = 0;
      for (int k = 0; k < size; k++) {
        product[i][j] += arr1[i][k] * arr2[k][j];
      }
    }
  }
  display_matrix(product, size);
}

// Function to transpose a matrix
void transpose_matrix(int arr[MAX_SIZE][MAX_SIZE], int size) {
  int transpose[MAX_SIZE][MAX_SIZE];
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      transpose[i][j] = arr[j][i];
    }
  }
  display_matrix(transpose, size);
}

int main() {
  int arr1[MAX_SIZE][MAX_SIZE], arr2[MAX_SIZE][MAX_SIZE];
  int size = 3;
  generate_matrix(arr1, size);
  generate_matrix(arr2, size);
  display_matrix(arr1, size);
  display_matrix(arr2, size);
  add_matrices(arr1, arr2, size);
  multiply_matrices(arr1, arr2, size);
  transpose_matrix(arr1, size);
  return 0;
}