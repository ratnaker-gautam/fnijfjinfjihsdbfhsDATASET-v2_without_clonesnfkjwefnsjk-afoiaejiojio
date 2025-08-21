//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

/*
 * Knuth-Morris-Pratt string matching algorithm
 * Time complexity: O(n + m)
 * Space complexity: O(m)
 * where n is the length of the text and m is the length of the pattern.
 */
int kmp(char* text, char* pattern) {
  int n = strlen(text);
  int m = strlen(pattern);

  int lps[m];
  compute_lps(pattern, m, lps);

  int i, j;
  i = j = 0;
  while (i < n) {
    if (pattern[j] == text[i]) {
      i++;
      j++;
    }
    if (j == m) {
      return i - j;
    } else if (i < n && pattern[j] != text[i]) {
      if (j != 0) {
        j = lps[j - 1];
      } else {
        i++;
      }
    }
  }

  return -1;
}

/*
 * Preprocess the pattern to compute the longest proper prefix
 * that is also a suffix.
 * Time complexity: O(m)
 * Space complexity: O(m)
 * where m is the length of the pattern.
 */
void compute_lps(char* pattern, int m, int* lps) {
  int i, j;
  i = j = 0;

  lps[0] = 0;

  while (i < m) {
    if (pattern[i] == pattern[j]) {
      j++;
      lps[i] = j;
      i++;
    } else if (j != 0) {
      j = lps[j - 1];
    } else {
      lps[i] = 0;
      i++;
    }
  }
}

int main() {
  char* text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit.";
  char* pattern = "ipsum";

  int index = kmp(text, pattern);
  if (index != -1) {
    printf("Pattern found at index %d\n", index);
  } else {
    printf("Pattern not found\n");
  }

  return 0;
}