//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int min(int a, int b, int c) {
  int min = a;
  if (b < min) {
    min = b;
  }
  if (c < min) {
    min = c;
  }
  return min;
}

int levenshtein_distance(char *str1, char *str2) {
  int len1 = strlen(str1);
  int len2 = strlen(str2);

  int matrix[len1 + 1][len2 + 1];

  for (int i = 0; i <= len1; i++) {
    matrix[i][0] = i;
  }
  for (int j = 0; j <= len2; j++) {
    matrix[0][j] = j;
  }

  for (int i = 1; i <= len1; i++) {
    for (int j = 1; j <= len2; j++) {
      if (str1[i - 1] == str2[j - 1]) {
        matrix[i][j] = matrix[i - 1][j - 1];
      } else {
        matrix[i][j] = min(matrix[i - 1][j], matrix[i][j - 1], matrix[i - 1][j - 1]) + 1;
      }
    }
  }

  return matrix[len1][len2];
}

int main() {
  char str1[] = "My heart";
  char str2[] = "Your heart";

  int distance = levenshtein_distance(str1, str2);

  printf("The Levenshtein distance between \"%s\" and \"%s\" is %d.\n", str1, str2, distance);

  if (distance == 0) {
    printf("Our hearts beat in perfect harmony.\n");
  } else if (distance == 1) {
    printf("Our hearts have a slight flutter, but we are still in sync.\n");
  } else if (distance == 2) {
    printf("Our hearts have a bit of a skip, but we'll find our rhythm again.\n");
  } else if (distance == 3) {
    printf("Our hearts have a bit of a struggle, but we'll overcome it together.\n");
  } else {
    printf("Our hearts have grown apart, but we can find our way back to each other.\n");
  }

  return 0;
}