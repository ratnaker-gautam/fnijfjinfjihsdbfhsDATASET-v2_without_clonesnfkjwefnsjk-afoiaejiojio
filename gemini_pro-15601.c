//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Levenshtein Distance Calculator
int levenshtein_distance(char *str1, char *str2) {
  int len1 = strlen(str1);
  int len2 = strlen(str2);

  // Create a matrix to store the distances
  int matrix[len1 + 1][len2 + 1];

  // Initialize the first row and column
  for (int i = 0; i <= len1; i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= len2; j++) {
    matrix[0][j] = j;
  }

  // Calculate the distances
  for (int i = 1; i <= len1; i++) {
    for (int j = 1; j <= len2; j++) {
      int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
      matrix[i][j] = min(matrix[i - 1][j] + 1,  // Deletion
                           matrix[i][j - 1] + 1,  // Insertion
                           matrix[i - 1][j - 1] + cost);  // Substitution
    }
  }

  // Return the distance
  return matrix[len1][len2];
}

// Minimum of three integers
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

// Main function
int main() {
  char str1[] = "kitten";
  char str2[] = "sitting";

  int distance = levenshtein_distance(str1, str2);

  printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", str1, str2, distance);

  return 0;
}