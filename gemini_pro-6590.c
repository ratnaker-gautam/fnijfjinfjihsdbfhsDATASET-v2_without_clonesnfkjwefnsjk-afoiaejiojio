//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
char *reverseString(char *str) {
  int len = strlen(str);
  char *newStr = malloc(len + 1);
  for (int i = 0; i < len; i++) {
    newStr[len - i - 1] = str[i];
  }
  newStr[len] = '\0';
  return newStr;
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    if (str[i] != str[len - i - 1]) {
      return 0;
    }
  }
  return 1;
}

// Function to find the longest substring that is a palindrome
char *getLongestPalindromeSubstring(char *str) {
  int len = strlen(str);
  int maxLen = 0;
  int startIndex = 0;
  for (int i = 0; i < len; i++) {
    for (int j = i + 1; j < len; j++) {
      char *substring = strndup(str + i, j - i);
      if (isPalindrome(substring) && j - i > maxLen) {
        maxLen = j - i;
        startIndex = i;
      }
      free(substring);
    }
  }
  return strndup(str + startIndex, maxLen);
}

// Function to find all the occurrences of a substring in a string
char **findAllOccurrences(char *str, char *substring) {
  int len = strlen(str);
  int subLen = strlen(substring);
  char **occurrences = malloc(sizeof(char *) * len);
  int count = 0;
  for (int i = 0; i < len - subLen + 1; i++) {
    char *currentSubstring = strndup(str + i, subLen);
    if (strcmp(currentSubstring, substring) == 0) {
      occurrences[count] = strdup(str + i);
      count++;
    }
    free(currentSubstring);
  }
  occurrences[count] = NULL;
  return occurrences;
}

// Function to print a string in a box
void printStringInBox(char *str) {
  int len = strlen(str);
  printf("+");
  for (int i = 0; i < len + 2; i++) {
    printf("-");
  }
  printf("+\n");
  printf("| ");
  printf("%s", str);
  printf(" |\n");
  printf("+");
  for (int i = 0; i < len + 2; i++) {
    printf("-");
  }
  printf("+\n");
}

int main() {
  char str[] = "Hello, world!";

  // Reverse the string
  char *reversedString = reverseString(str);
  printf("Reversed string: %s\n", reversedString);
  free(reversedString);

  // Check if the string is a palindrome
  if (isPalindrome(str)) {
    printf("The string is a palindrome.\n");
  } else {
    printf("The string is not a palindrome.\n");
  }

  // Find the longest substring that is a palindrome
  char *longestPalindromeSubstring = getLongestPalindromeSubstring(str);
  printf("Longest palindrome substring: %s\n", longestPalindromeSubstring);
  free(longestPalindromeSubstring);

  // Find all the occurrences of a substring in a string
  char **occurrences = findAllOccurrences(str, "ll");
  printf("Occurrences of \"ll\": ");
  for (int i = 0; occurrences[i] != NULL; i++) {
    printf("%s ", occurrences[i]);
    free(occurrences[i]);
  }
  printf("\n");
  free(occurrences);

  // Print the string in a box
  printStringInBox(str);

  return 0;
}