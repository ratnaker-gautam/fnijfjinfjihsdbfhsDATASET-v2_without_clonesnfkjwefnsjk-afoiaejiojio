//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
char* reverse(char* str) {
  int len = strlen(str);
  char* reversed = malloc(len + 1);
  for (int i = 0; i < len; i++) {
    reversed[i] = str[len - 1 - i];
  }
  reversed[len] = '\0';
  return reversed;
}

// Function to find the longest palindrome in a string
char* longestPalindrome(char* str) {
  int len = strlen(str);
  int maxLen = 1;
  int start = 0;
  int end = 0;
  for (int i = 0; i < len; i++) {
    for (int j = i + 1; j < len; j++) {
      int len2 = j - i + 1;
      if (len2 > maxLen && strncmp(str + i, str + j - len2 + 1, len2) == 0) {
        maxLen = len2;
        start = i;
        end = j;
      }
    }
  }
  char* palindrome = malloc(maxLen + 1);
  strncpy(palindrome, str + start, maxLen);
  palindrome[maxLen] = '\0';
  return palindrome;
}

// Function to find the longest common substring in two strings
char* longestCommonSubstring(char* str1, char* str2) {
  int len1 = strlen(str1);
  int len2 = strlen(str2);
  int maxLen = 0;
  int start = 0;
  int end = 0;
  for (int i = 0; i < len1; i++) {
    for (int j = 0; j < len2; j++) {
      int len2 = j - i + 1;
      if (len2 > maxLen && strncmp(str1 + i, str2 + j - len2 + 1, len2) == 0) {
        maxLen = len2;
        start = i;
        end = j;
      }
    }
  }
  char* substring = malloc(maxLen + 1);
  strncpy(substring, str1 + start, maxLen);
  substring[maxLen] = '\0';
  return substring;
}

// Function to find the longest repeating substring in a string
char* longestRepeatingSubstring(char* str) {
  int len = strlen(str);
  int maxLen = 1;
  int start = 0;
  int end = 0;
  for (int i = 0; i < len; i++) {
    for (int j = i + 1; j < len; j++) {
      int len2 = j - i + 1;
      if (len2 > maxLen && strncmp(str + i, str + j - len2 + 1, len2) == 0) {
        maxLen = len2;
        start = i;
        end = j;
      }
    }
  }
  char* substring = malloc(maxLen + 1);
  strncpy(substring, str + start, maxLen);
  substring[maxLen] = '\0';
  return substring;
}

int main() {
  // Example strings
  char* str1 = "Hello World!";
  char* str2 = "Hello World!";
  char* str3 = "Hello World! How are you?";

  // Reverse a string
  char* reversed = reverse(str1);
  printf("Reversed string: %s\n", reversed);

  // Find the longest palindrome in a string
  char* palindrome = longestPalindrome(str1);
  printf("Longest palindrome: %s\n", palindrome);

  // Find the longest common substring in two strings
  char* substring = longestCommonSubstring(str1, str2);
  printf("Longest common substring: %s\n", substring);

  // Find the longest repeating substring in a string
  char* repeatingSubstring = longestRepeatingSubstring(str3);
  printf("Longest repeating substring: %s\n", repeatingSubstring);

  // Free allocated memory
  free(reversed);
  free(palindrome);
  free(substring);
  free(repeatingSubstring);

  return 0;
}