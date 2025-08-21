//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int levenshtein_distance(const char *s1, const char *s2) {
  size_t len1 = strlen(s1);
  size_t len2 = strlen(s2);

  int **matrix = malloc((len1 + 1) * sizeof(int *));
  for (size_t i = 0; i <= len1; i++) {
    matrix[i] = malloc((len2 + 1) * sizeof(int));
  }

  for (size_t i = 0; i <= len1; i++) {
    matrix[i][0] = i;
  }

  for (size_t j = 1; j <= len2; j++) {
    matrix[0][j] = j;
  }

  for (size_t i = 1; i <= len1; i++) {
    for (size_t j = 1; j <= len2; j++) {
      int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;

      matrix[i][j] = MIN(MIN(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1),
                         matrix[i - 1][j - 1] + cost);
    }
  }

  int distance = matrix[len1][len2];

  for (size_t i = 0; i <= len1; i++) {
    free(matrix[i]);
  }
  free(matrix);

  return distance;
}

int main() {
  const char *s1 = "kitten";
  const char *s2 = "sitting";

  int distance = levenshtein_distance(s1, s2);

  printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", s1, s2,
         distance);

  return 0;
}