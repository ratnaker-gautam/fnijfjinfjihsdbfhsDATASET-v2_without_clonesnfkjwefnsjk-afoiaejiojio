//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: creative
#include <stdio.h>
#include <string.h>

// Define the cost of each operation
#define COST_INSERT 1
#define COST_DELETE 1
#define COST_SUBSTITUTE 1

// Calculate the Levenshtein distance between two strings
int levenshtein(char *s1, char *s2) {
  // Create a matrix to store the distances
  int m = strlen(s1) + 1;
  int n = strlen(s2) + 1;
  int d[m][n];

  // Initialize the first row and column of the matrix
  for (int i = 0; i < m; i++) {
    d[i][0] = i * COST_DELETE;
  }
  for (int j = 0; j < n; j++) {
    d[0][j] = j * COST_INSERT;
  }

  // Calculate the rest of the matrix
  for (int i = 1; i < m; i++) {
    for (int j = 1; j < n; j++) {
      if (s1[i - 1] == s2[j - 1]) {
        d[i][j] = d[i - 1][j - 1];
      } else {
        d[i][j] = fmin(fmin(d[i - 1][j] + COST_DELETE, d[i][j - 1] + COST_INSERT), d[i - 1][j - 1] + COST_SUBSTITUTE);
      }
    }
  }

  // Return the distance
  return d[m - 1][n - 1];
}

// A creative way to demonstrate the Levenshtein distance
int main() {
  // Define two strings with a known Levenshtein distance
  char *s1 = "kitten";
  char *s2 = "sitting";

  // Calculate the Levenshtein distance
  int distance = levenshtein(s1, s2);

  // Print the result
  printf("The Levenshtein distance between '%s' and '%s' is %d.\n", s1, s2, distance);

  return 0;
}