//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: cheerful
#include <stdio.h>
#include <string.h>

// A cheerful Levenshtein Distance Calculator!

// Our trusty distance matrix
int distance_matrix[256][256];

// Initialize our distance matrix with sunshine and rainbows
void init_distance_matrix() {
  for (int i = 0; i < 256; i++) {
    for (int j = 0; j < 256; j++) {
      // If the characters are the same, they're best friends!
      if (i == j) {
        distance_matrix[i][j] = 0;
      } else {
        // Otherwise, they need a little distance!
        distance_matrix[i][j] = 1;
      }
    }
  }
}

// Calculate the distance between two strings with a skip in their step
int levenshtein_skip(const char *s1, const char *s2) {
  // Grab the lengths of our strings
  int m = strlen(s1);
  int n = strlen(s2);

  // Create a matrix to hold our distances
  int matrix[m + 1][n + 1];

  // Initialize the first row and column with lovely zeros
  for (int i = 0; i <= m; i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= n; j++) {
    matrix[0][j] = j;
  }

  // Calculate the distances, adding a skip option
  for (int i = 1; i <= m; i++) {
    for (int j = 1; j <= n; j++) {
      int cost = distance_matrix[s1[i - 1]][s2[j - 1]];
      matrix[i][j] = fmin(fmin(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1), matrix[i - 1][j - 1] + cost);
      if (i > 1 && j > 1 && s1[i - 2] == s2[j - 1] && s1[i - 1] == s2[j - 2]) {
        matrix[i][j] = fmin(matrix[i][j], matrix[i - 2][j - 2] + cost);
      }
    }
  }

  // Return the distance with a cheerful smile!
  return matrix[m][n];
}

int main() {
  // Initialize our distance matrix with warmth and fuzzies
  init_distance_matrix();

  // Two strings to compare, let's have some fun!
  char s1[] = "Sunshine";
  char s2[] = "Rainbows";

  // Calculate the distance with a skip in our step
  int distance = levenshtein_skip(s1, s2);

  // Print the distance with a dash of optimism
  printf("The Levenshtein distance between '%s' and '%s' with skip: %d\n", s1, s2, distance);

  return 0;
}