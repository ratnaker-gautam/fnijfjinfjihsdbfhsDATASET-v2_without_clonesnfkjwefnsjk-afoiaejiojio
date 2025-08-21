//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int cost;
  int prev;
} cell;

int min(int a, int b, int c) {
  int m = a;
  if (b < m) m = b;
  if (c < m) m = c;
  return m;
}

int levenshtein_distance(char *s1, char *s2) {
  int m = strlen(s1) + 1;
  int n = strlen(s2) + 1;
  cell **matrix = malloc(sizeof(cell *) * m);
  for (int i = 0; i < m; i++) {
    matrix[i] = malloc(sizeof(cell) * n);
  }
  for (int i = 1; i < m; i++) {
    matrix[i][0].cost = i;
    matrix[i][0].prev = 0;
  }
  for (int j = 1; j < n; j++) {
    matrix[0][j].cost = j;
    matrix[0][j].prev = 1;
  }
  for (int i = 1; i < m; i++) {
    for (int j = 1; j < n; j++) {
      int cost = s1[i - 1] == s2[j - 1] ? 0 : 1;
      matrix[i][j].cost = min(matrix[i - 1][j].cost + 1, matrix[i][j - 1].cost + 1, matrix[i - 1][j - 1].cost + cost);
      matrix[i][j].prev = matrix[i][j].cost == matrix[i - 1][j - 1].cost + cost ? 2 : (matrix[i][j].cost == matrix[i - 1][j].cost + 1 ? 0 : 1);
    }
  }
  int distance = matrix[m - 1][n - 1].cost;
  free(matrix);
  return distance;
}

int main() {
  char s1[] = "Runners";
  char s2[] = "Corporations";
  int distance = levenshtein_distance(s1, s2);
  printf("The Levenshtein distance between '%s' and '%s' is: %d\n", s1, s2, distance);
  return 0;
}