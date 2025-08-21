//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
char *reverse(char *str) {
  int len = strlen(str);
  char *reversed = malloc(len + 1);
  int i;
  for (i = 0; i < len; i++) {
    reversed[i] = str[len - i - 1];
  }
  reversed[len] = '\0';
  return reversed;
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
  int len = strlen(str);
  int i;
  for (i = 0; i < len / 2; i++) {
    if (str[i] != str[len - i - 1]) {
      return 0;
    }
  }
  return 1;
}

// Function to find the longest palindrome in a string
char *longest_palindrome(char *str) {
  int len = strlen(str);
  int max_len = 0;
  char *longest = NULL;
  int i, j, k;
  for (i = 0; i < len; i++) {
    for (j = i + 1; j < len; j++) {
      char *substring = malloc(j - i + 1);
      strncpy(substring, &str[i], j - i);
      substring[j - i] = '\0';
      if (is_palindrome(substring) && strlen(substring) > max_len) {
        max_len = strlen(substring);
        longest = substring;
      }
      free(substring);
    }
  }
  return longest;
}

int main() {
  char *str = "Hello, world!";
  printf("Original string: %s\n", str);
  printf("Reversed string: %s\n", reverse(str));
  if (is_palindrome(str)) {
    printf("%s is a palindrome\n", str);
  } else {
    printf("%s is not a palindrome\n", str);
  }
  char *longest_pal = longest_palindrome(str);
  printf("Longest palindrome in %s: %s\n", str, longest_pal);
  free(longest_pal);
  return 0;
}