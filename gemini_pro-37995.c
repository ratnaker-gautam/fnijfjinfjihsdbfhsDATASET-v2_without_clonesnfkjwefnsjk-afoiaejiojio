//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Claude Shannon's entropy function
double entropy(int *counts, int n) {
  double sum = 0;
  for (int i = 0; i < n; i++) {
    if (counts[i] > 0) {
      double p = (double)counts[i] / n;
      sum -= p * log2(p);
    }
  }
  return sum;
}

// Sanitizes user input by removing all characters that are not in the allowed set
void sanitize_input(char *input, char *allowed) {
  int n = strlen(input);
  int m = strlen(allowed);
  int counts[m];
  for (int i = 0; i < m; i++) {
    counts[i] = 0;
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (input[i] == allowed[j]) {
        counts[j]++;
      }
    }
  }
  double h = entropy(counts, m);
  if (h < 0.5) {
    printf("Input is not sufficiently random. Please try again.\n");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < n; i++) {
    int found = 0;
    for (int j = 0; j < m; j++) {
      if (input[i] == allowed[j]) {
        found = 1;
        break;
      }
    }
    if (!found) {
      input[i] = '\0';
    }
  }
}

int main() {
  char input[1024];
  char allowed[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,?! ";

  printf("Enter your input: ");
  fgets(input, sizeof(input), stdin);

  sanitize_input(input, allowed);

  printf("Sanitized input: %s\n", input);

  return 0;
}