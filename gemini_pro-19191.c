//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: invasive
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t max(size_t a, size_t b) { return a > b ? a : b; }

static size_t min(size_t a, size_t b) { return a < b ? a : b; }

static size_t levenshtein(const char *s1, size_t len1, const char *s2, size_t len2,
                           size_t max_distance) {
  size_t **matrix = malloc((len1 + 1) * sizeof(size_t *));
  if (!matrix) return max_distance + 1;

  for (size_t i = 0; i <= len1; ++i) {
    matrix[i] = malloc((len2 + 1) * sizeof(size_t));
    if (!matrix[i]) {
      for (size_t j = 0; j < i; ++j) free(matrix[j]);
      free(matrix);
      return max_distance + 1;
    }
  }

  for (size_t i = 0; i <= len1; ++i) matrix[i][0] = i;
  for (size_t j = 0; j <= len2; ++j) matrix[0][j] = j;

  for (size_t i = 1; i <= len1; ++i) {
    for (size_t j = 1; j <= len2; ++j) {
      size_t cost = s1[i - 1] != s2[j - 1];
      matrix[i][j] =
          min(min(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1),
               matrix[i - 1][j - 1] + cost);
    }
  }

  size_t distance = matrix[len1][len2];
  for (size_t i = 0; i <= len1; ++i) free(matrix[i]);
  free(matrix);
  return distance;
}

int main() {
  const char *s1 = "hello";
  const char *s2 = "world";
  size_t max_distance = 3;

  size_t distance = levenshtein(s1, strlen(s1), s2, strlen(s2), max_distance);

  if (distance > max_distance)
    puts("The strings are too different to compare.");
  else
    printf("The Levenshtein distance between \"%s\" and \"%s\" is %zu.\n", s1, s2,
             distance);

  return 0;
}