//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Declare the function to calculate the Levenshtein distance
int levenshtein(const char *str1, const char *str2);

// Declare the main function
int main() {
  // Declare the two strings to be compared
  char str1[] = "Hello";
  char str2[] = "World";

  // Calculate the Levenshtein distance between the two strings
  int distance = levenshtein(str1, str2);

  // Print the Levenshtein distance
  printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", str1, str2, distance);

  return 0;
}

// Define the function to calculate the Levenshtein distance
int levenshtein(const char *str1, const char *str2) {
  // Declare the variables to store the length of the strings
  int len1 = strlen(str1);
  int len2 = strlen(str2);

  // Create a matrix to store the Levenshtein distances
  int matrix[len1 + 1][len2 + 1];

  // Initialize the first row and column of the matrix
  for (int i = 0; i <= len1; i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= len2; j++) {
    matrix[0][j] = j;
  }

  // Calculate the Levenshtein distances
  for (int i = 1; i <= len1; i++) {
    for (int j = 1; j <= len2; j++) {
      int cost = str1[i - 1] == str2[j - 1] ? 0 : 1;

      matrix[i][j] = min(matrix[i - 1][j] + 1,
                           matrix[i][j - 1] + 1,
                           matrix[i - 1][j - 1] + cost);
    }
  }

  // Return the Levenshtein distance
  return matrix[len1][len2];
}

// Define the function to find the minimum of three integers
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