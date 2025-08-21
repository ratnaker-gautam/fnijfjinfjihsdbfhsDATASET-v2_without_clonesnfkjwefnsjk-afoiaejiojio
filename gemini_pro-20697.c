//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The Levenshtein distance is a measure of the similarity between two strings.
// It is often used to find the minimum number of edits (insertions, deletions,
// or substitutions) required to transform one string into another.

// This function calculates the Levenshtein distance between two strings.
int levenshtein(const char *s1, const char *s2) {
  // Create a matrix to store the Levenshtein distances between the prefixes
  // of s1 and s2.
  int m = strlen(s1) + 1;
  int n = strlen(s2) + 1;
  int d[m][n];

  // Initialize the first row and column of the matrix.
  for (int i = 0; i < m; i++) {
    d[i][0] = i;
  }
  for (int j = 0; j < n; j++) {
    d[0][j] = j;
  }

  // Calculate the Levenshtein distances between the prefixes of s1 and s2.
  for (int i = 1; i < m; i++) {
    for (int j = 1; j < n; j++) {
      int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
      d[i][j] = fmin(fmin(d[i - 1][j] + 1, d[i][j - 1] + 1), d[i - 1][j - 1] + cost);
    }
  }

  // Return the Levenshtein distance between s1 and s2.
  return d[m - 1][n - 1];
}

// This function prints the Levenshtein distance between two strings.
void print_levenshtein(const char *s1, const char *s2) {
  int distance = levenshtein(s1, s2);
  printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", s1, s2, distance);
}

// This function tests the Levenshtein distance function.
void test_levenshtein() {
  print_levenshtein("kitten", "sitting");
  print_levenshtein("hello", "jello");
  print_levenshtein("computer", "science");
}

// This is the main function.
int main() {
  test_levenshtein();
  return 0;
}