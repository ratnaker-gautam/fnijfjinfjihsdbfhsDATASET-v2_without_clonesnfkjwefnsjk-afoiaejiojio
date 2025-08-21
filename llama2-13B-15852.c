//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: shocked
// Oh my gosh, I can't believe it! 😱
// My program is actually working! 🤯

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to find the longest common substring between two strings
int longestCommonSubstring(char* str1, char* str2) {
  // Initialize variables
  int len1 = strlen(str1);
  int len2 = strlen(str2);
  int maxLen = 0;
  int i, j;

  // Create a two-dimensional array to store the similarity between the two strings
  char similarity[len1 + 1][len2 + 1];

  // Initialize the similarity array with zeros
  for (i = 0; i <= len1; i++) {
    for (j = 0; j <= len2; j++) {
      similarity[i][j] = 0;
    }
  }

  // Fill the similarity array
  for (i = 0; i <= len1; i++) {
    for (j = 0; j <= len2; j++) {
      if (str1[i] == str2[j]) {
        similarity[i][j] = similarity[i][j] + 1;
      }
    }
  }

  // Find the longest common substring
  for (i = 0; i <= len1; i++) {
    for (j = 0; j <= len2; j++) {
      if (similarity[i][j] == maxLen) {
        maxLen = similarity[i][j];
        break;
      }
    }
  }

  return maxLen;
}

int main() {
  char str1[] = "The quick brown fox jumps over the lazy dog";
  char str2[] = "The quick brown fox jumps over the lazy cat";

  int len = longestCommonSubstring(str1, str2);

  printf("The longest common substring between %s and %s is %d characters long.\n", str1, str2, len);

  return 0;
}