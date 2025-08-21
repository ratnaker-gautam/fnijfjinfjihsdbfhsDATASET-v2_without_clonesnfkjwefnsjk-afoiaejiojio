//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEN 100

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate two random strings
  char str1[MAX_LEN];
  char str2[MAX_LEN];
  for (int i = 0; i < MAX_LEN; i++) {
    str1[i] = (rand() % 26) + 'a';
    str2[i] = (rand() % 26) + 'a';
  }

  // Print the two strings
  printf("String 1: %s\n", str1);
  printf("String 2: %s\n", str2);

  // Calculate the Levenshtein distance
  int distance = levenshtein(str1, str2);

  // Print the Levenshtein distance
  printf("Levenshtein distance: %d\n", distance);

  return 0;
}

// Levenshtein distance algorithm
int levenshtein(char* str1, char* str2) {
  // Create a matrix to store the Levenshtein distances
  int matrix[strlen(str1) + 1][strlen(str2) + 1];

  // Initialize the first row and column of the matrix
  for (int i = 0; i <= strlen(str1); i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= strlen(str2); j++) {
    matrix[0][j] = j;
  }

  // Fill in the rest of the matrix
  for (int i = 1; i <= strlen(str1); i++) {
    for (int j = 1; j <= strlen(str2); j++) {
      if (str1[i - 1] == str2[j - 1]) {
        matrix[i][j] = matrix[i - 1][j - 1];
      } else {
        matrix[i][j] = 1 + min(matrix[i - 1][j], matrix[i][j - 1], matrix[i - 1][j - 1]);
      }
    }
  }

  // Return the Levenshtein distance
  return matrix[strlen(str1)][strlen(str2)];
}

// Minimum of three numbers
int min(int a, int b, int c) {
  if (a < b) {
    return a < c ? a : c;
  } else {
    return b < c ? b : c;
  }
}