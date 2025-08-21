//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: happy
#include <stdio.h>
#include <string.h>

// Happy Greetings! 🌞
// Function to calculate the Levenshtein Distance between two strings
// Created with love and joy ❤️
int levenshtein_distance(char *str1, char *str2, int m, int n) {
  int d[m + 1][n + 1];

  // Initialization
  for (int i = 0; i <= m; i++) {
    d[i][0] = i;
  }

  for (int j = 0; j <= n; j++) {
    d[0][j] = j;
  }

  // Filling the matrix with costs
  for (int i = 1; i <= m; i++) {
    for (int j = 1; j <= n; j++) {
      int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
      d[i][j] = 1 + min(d[i - 1][j], d[i][j - 1], d[i - 1][j - 1]) + cost;
    }
  }

  return d[m][n];
}

// Function to find the minimum of three integers
int min(int x, int y, int z) {
  int min = x;

  if (y < min) {
    min = y;
  }

  if (z < min) {
    min = z;
  }

  return min;
}

// Main function to test the Levenshtein Distance Calculator
int main() {
  char str1[50] = "Kangaroos";
  char str2[50] = "Levenshtein";

  int m = strlen(str1);
  int n = strlen(str2);

  printf("Levenshtein Distance between '%s' and '%s': %d\n", str1, str2,
         levenshtein_distance(str1, str2, m, n));

  return 0;
}