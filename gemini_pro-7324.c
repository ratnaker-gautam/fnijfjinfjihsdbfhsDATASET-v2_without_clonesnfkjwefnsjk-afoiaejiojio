//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int min(int a, int b, int c) {
  if (a < b) {
    if (a < c) {
      return a;
    } else {
      return c;
    }
  } else {
    if (b < c) {
      return b;
    } else {
      return c;
    }
  }
}

int levenshtein(const char *s1, const char *s2) {
  int s1len = strlen(s1);
  int s2len = strlen(s2);

  int matrix[s1len + 1][s2len + 1];

  for (int i = 0; i <= s1len; i++) { matrix[i][0] = i; }
  for (int j = 0; j <= s2len; j++) { matrix[0][j] = j; }

  int cost;

  for (int i = 1; i <= s1len; i++) {
    for (int j = 1; j <= s2len; j++) {
      if (s1[i - 1] == s2[j - 1]) {
        cost = 0;
      } else {
        cost = 1;
      }

      int above = matrix[i - 1][j];
      int left = matrix[i][j - 1];
      int diag = matrix[i - 1][j - 1];

      matrix[i][j] = min(above + 1, left + 1, diag + cost);
    }
  }

  return matrix[s1len][s2len];
}

int main() {
  char s1[] = "kitten";
  char s2[] = "sitting";

  int distance = levenshtein(s1, s2);

  printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", s1, s2,
         distance);

  return EXIT_SUCCESS;
}