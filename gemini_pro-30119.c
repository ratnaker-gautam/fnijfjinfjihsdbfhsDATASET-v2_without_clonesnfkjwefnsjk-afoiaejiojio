//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

// Set the stage for our star-crossed lovers
#define ROMEO "Romeo"
#define JULIET "Juliet"

// Calculate the distance between their names
int levenshtein(const char *a, const char *b) {
  size_t len_a = strlen(a);
  size_t len_b = strlen(b);

  int matrix[len_a + 1][len_b + 1];

  // Initialize the matrix
  for (size_t i = 0; i <= len_a; i++) {
    matrix[i][0] = i;
  }
  for (size_t j = 0; j <= len_b; j++) {
    matrix[0][j] = j;
  }

  // Fill the matrix with pairwise distances
  for (size_t i = 1; i <= len_a; i++) {
    for (size_t j = 1; j <= len_b; j++) {
      int cost = (a[i - 1] != b[j - 1]);

      matrix[i][j] = fmin(
        matrix[i - 1][j - 1] + cost,             // Substitution
        fmin(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1)  // Insertion, Deletion
      );
    }
  }

  // Return the distance
  return matrix[len_a][len_b];
}

int main(void) {
  // Declare our star-crossed lovers
  char romeo[] = ROMEO;
  char juliet[] = JULIET;

  // Calculate their distance
  int distance = levenshtein(romeo, juliet);

  // Print their tragic tale
  printf("Romeo and Juliet, a tragic pair,\n");
  printf("Distance between their names: %d\n", distance);
  printf("A tale of love, loss, and despair.\n");

  return 0;
}