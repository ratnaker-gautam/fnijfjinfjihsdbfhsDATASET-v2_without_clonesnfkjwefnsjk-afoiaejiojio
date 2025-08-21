//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
char *reverse(char *str) {
  int len = strlen(str);
  char *reversed = malloc(len + 1);
  for (int i = 0; i < len; i++) {
    reversed[len - i - 1] = str[i];
  }
  reversed[len] = '\0';
  return reversed;
}

// Function to find the longest palindrome in a string
char *longest_palindrome(char *str) {
  int len = strlen(str);
  char *longest = malloc(len + 1);
  longest[0] = '\0';
  for (int i = 0; i < len; i++) {
    for (int j = i + 1; j <= len; j++) {
      char *substring = malloc(j - i + 1);
      strncpy(substring, str + i, j - i);
      substring[j - i] = '\0';
      if (strcmp(substring, reverse(substring)) == 0 && strlen(substring) > strlen(longest)) {
        strcpy(longest, substring);
      }
      free(substring);
    }
  }
  return longest;
}

// Function to find the most frequent character in a string
char most_frequent_character(char *str) {
  int len = strlen(str);
  int frequencies[256] = {0};
  for (int i = 0; i < len; i++) {
    frequencies[str[i]]++;
  }
  char most_frequent = '\0';
  int max_frequency = 0;
  for (int i = 0; i < 256; i++) {
    if (frequencies[i] > max_frequency) {
      most_frequent = i;
      max_frequency = frequencies[i];
    }
  }
  return most_frequent;
}

int main() {
  char *str = "Hello world!";

  // Reverse the string
  char *reversed_str = reverse(str);
  printf("Reversed string: %s\n", reversed_str);

  // Find the longest palindrome in the string
  char *longest_palindrome_str = longest_palindrome(str);
  printf("Longest palindrome: %s\n", longest_palindrome_str);

  // Find the most frequent character in the string
  char most_frequent_char = most_frequent_character(str);
  printf("Most frequent character: %c\n", most_frequent_char);

  // Free the allocated memory
  free(reversed_str);
  free(longest_palindrome_str);

  return 0;
}