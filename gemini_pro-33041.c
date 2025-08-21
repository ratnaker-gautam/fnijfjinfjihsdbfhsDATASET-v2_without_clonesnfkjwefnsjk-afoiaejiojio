//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Levenshtein distance calculation function
int levenshtein(char *str1, char *str2) {
  // Create a matrix to store the distances
  int matrix[strlen(str1) + 1][strlen(str2) + 1];

  // Initialize the first row and column of the matrix
  for (int i = 0; i <= strlen(str1); i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= strlen(str2); j++) {
    matrix[0][j] = j;
  }

  // Calculate the distances for the rest of the matrix
  for (int i = 1; i <= strlen(str1); i++) {
    for (int j = 1; j <= strlen(str2); j++) {
      if (str1[i - 1] == str2[j - 1]) {
        matrix[i][j] = matrix[i - 1][j - 1];
      } else {
        int min = matrix[i - 1][j - 1];
        if (matrix[i - 1][j] < min) {
          min = matrix[i - 1][j];
        }
        if (matrix[i][j - 1] < min) {
          min = matrix[i][j - 1];
        }
        matrix[i][j] = min + 1;
      }
    }
  }

  // Return the distance
  return matrix[strlen(str1)][strlen(str2)];
}

// Main function
int main() {
  // Get the two strings from the user
  char str1[100], str2[100];
  printf("Enter the first string: ");
  scanf("%s", str1);
  printf("Enter the second string: ");
  scanf("%s", str2);

  // Calculate the Levenshtein distance
  int distance = levenshtein(str1, str2);

  // Print the distance
  printf("The Levenshtein distance between the two strings is %d\n", distance);

  return 0;
}