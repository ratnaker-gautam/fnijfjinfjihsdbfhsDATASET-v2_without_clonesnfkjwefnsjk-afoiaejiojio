//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Calculate the Levenshtein distance between two strings.
int levenshtein(char *str1, char *str2) {
  // Create a matrix to store the Levenshtein distances.
  int matrix[strlen(str1) + 1][strlen(str2) + 1];

  // Initialize the first row and column of the matrix.
  for (int i = 0; i <= strlen(str1); i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= strlen(str2); j++) {
    matrix[0][j] = j;
  }

  // Calculate the Levenshtein distances for the remaining cells in the matrix.
  for (int i = 1; i <= strlen(str1); i++) {
    for (int j = 1; j <= strlen(str2); j++) {
      if (str1[i - 1] == str2[j - 1]) {
        matrix[i][j] = matrix[i - 1][j - 1];
      } else {
        matrix[i][j] = 1 + min(matrix[i - 1][j], matrix[i][j - 1], matrix[i - 1][j - 1]);
      }
    }
  }

  // Return the Levenshtein distance between the two strings.
  return matrix[strlen(str1)][strlen(str2)];
}

// Find the minimum of three numbers.
int min(int a, int b, int c) {
  int min = a;
  if (b < min) {
    min = b;
  }
  if (c < min) {
    min = c;
  }
  return min;
}

// Main function.
int main() {
  // Get the two strings from the user.
  char str1[100];
  char str2[100];
  printf("Enter the first string: ");
  gets(str1);
  printf("Enter the second string: ");
  gets(str2);

  // Calculate the Levenshtein distance between the two strings.
  int distance = levenshtein(str1, str2);

  // Print the Levenshtein distance.
  printf("The Levenshtein distance between the two strings is: %d\n", distance);

  return 0;
}