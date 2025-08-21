//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

// Function to reverse a string
void reverse(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }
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

// Function to find the longest palindrome in a string
char *longestPalindrome(char *str) {
  int len = strlen(str);
  char *longest = "";
  int maxLen = 0;
  for (int i = 0; i < len; i++) {
    for (int j = i + 1; j < len; j++) {
      char *substring = strndup(str + i, j - i + 1);
      if (isPalindrome(substring) && strlen(substring) > maxLen) {
        longest = substring;
        maxLen = strlen(substring);
      }
      free(substring);
    }
  }
  return longest;
}

// Function to print the longest palindrome in a string
void printLongestPalindrome(char *str) {
  char *longest = longestPalindrome(str);
  if (strlen(longest) == 0) {
    printf("No palindrome found\n");
  } else {
    printf("The longest palindrome is: %s\n", longest);
  }
}

int main() {
  char str[] = "abracadabra";
  printLongestPalindrome(str);
  return 0;
}