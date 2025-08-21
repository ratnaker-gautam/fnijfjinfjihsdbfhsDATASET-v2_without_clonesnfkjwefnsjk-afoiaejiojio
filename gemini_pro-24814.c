//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: post-apocalyptic
#include <stdio.h>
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
  int m = strlen(s1) + 1;
  int n = strlen(s2) + 1;
  int d[m][n];

  for (int i = 0; i < m; i++) {
    d[i][0] = i;
  }

  for (int j = 0; j < n; j++) {
    d[0][j] = j;
  }

  for (int i = 1; i < m; i++) {
    for (int j = 1; j < n; j++) {
      if (s1[i - 1] == s2[j - 1]) {
        d[i][j] = d[i - 1][j - 1];
      } else {
        d[i][j] = min(d[i - 1][j], d[i][j - 1], d[i - 1][j - 1]) + 1;
      }
    }
  }

  return d[m - 1][n - 1];
}

int main() {
  char s1[] = "The quick brown fox jumped over the lazy dog";
  char s2[] = "The quick brown fox jumped over the lazy dogs";

  printf("Levenshtein distance between \"%s\" and \"%s\": %d\n", s1, s2, levenshtein(s1, s2));

  return 0;
}