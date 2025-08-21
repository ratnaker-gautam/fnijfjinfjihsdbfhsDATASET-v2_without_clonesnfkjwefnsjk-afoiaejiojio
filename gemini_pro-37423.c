//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_STRING_LENGTH 100

// Function prototypes
int levenshtein_distance(char *s1, char *s2);
void print_matrix(int **matrix, int n, int m);

// Main function
int main() {
  // Variables
  char *s1 = "The quick brown fox jumps over the lazy dog.";
  char *s2 = "The quick brown fox jumped over the lazy dog.";
  int distance;

  // Calculate the Levenshtein distance
  distance = levenshtein_distance(s1, s2);

  // Print the distance
  printf("The Levenshtein distance between '%s' and '%s' is %d.\n", s1, s2, distance);

  return 0;
}

// Function to calculate the Levenshtein distance
int levenshtein_distance(char *s1, char *s2) {
  // Variables
  int n = strlen(s1);
  int m = strlen(s2);
  int **matrix = (int **)malloc((n + 1) * sizeof(int *));

  // Initialize the matrix
  for (int i = 0; i <= n; i++) {
    matrix[i] = (int *)malloc((m + 1) * sizeof(int));
  }

  // Calculate the Levenshtein distance
  for (int i = 0; i <= n; i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= m; j++) {
    matrix[0][j] = j;
  }
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      if (s1[i - 1] == s2[j - 1]) {
        matrix[i][j] = matrix[i - 1][j - 1];
      } else {
        matrix[i][j] = 1 + fmin(fmin(matrix[i - 1][j], matrix[i][j - 1]), matrix[i - 1][j - 1]);
      }
    }
  }

  // Return the Levenshtein distance
  return matrix[n][m];
}

// Function to print the matrix
void print_matrix(int **matrix, int n, int m) {
  // Print the matrix
  for (int i = 0; i <= n; i++) {
    for (int j = 0; j <= m; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}