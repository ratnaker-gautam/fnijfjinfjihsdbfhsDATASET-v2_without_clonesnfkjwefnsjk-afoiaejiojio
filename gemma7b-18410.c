//Gemma-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: interoperable
#include <stdio.h>
#include <string.h>

int levenshtein(char *s, char *t) {
  int d = 0, i, j, k;
  int l_s = strlen(s);
  int l_t = strlen(t);

  if (l_s != l_t) {
    return -1;
  }

  int matrix[l_s + 1][l_t + 1];
  memset(matrix, 0, sizeof(int) * (l_s + 1) * (l_t + 1));

  for (i = 0; i <= l_s; i++) {
    matrix[i][0] = i;
  }

  for (j = 0; j <= l_t; j++) {
    matrix[0][j] = j;
  }

  for (i = 1; i <= l_s; i++) {
    for (j = 1; j <= l_t; j++) {
      k = matrix[i - 1][j] + 1;
      if (s[i - 1] == t[j - 1]) {
        k = matrix[i - 1][j - 1];
      }
      matrix[i][j] = k;
    }
  }

  return matrix[l_s][l_t];
}

int main() {
  char *s = "abc";
  char *t = "bcd";

  int distance = levenshtein(s, t);

  if (distance == -1) {
    printf("Error: Strings must have the same length.\n");
  } else {
    printf("Levenshtein distance: %d\n", distance);
  }

  return 0;
}