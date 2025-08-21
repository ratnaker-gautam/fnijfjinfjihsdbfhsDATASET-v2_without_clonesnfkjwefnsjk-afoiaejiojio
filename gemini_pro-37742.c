//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
  // Get the length of the string
  int len = strlen(str);

  // Check if the string is empty or has only one character
  if (len <= 1) {
    return 1;
  }

  // Compare the first and last characters of the string
  if (str[0] != str[len - 1]) {
    return 0;
  }

  // Recursively check if the remaining substring is a palindrome
  return isPalindrome(str + 1) && isPalindrome(str + len - 2);
}

// Function to test the palindrome checker on a set of strings
void testPalindromeChecker() {
  // Define an array of strings
  char *strings[] = {"radar", "kayak", "level", "racecar", "palindrome", "mom", "dad", "hello", "world", "12321"};

  // Get the number of strings in the array
  int numStrings = sizeof(strings) / sizeof(char *);

  // Create a histogram to track the number of palindromes and non-palindromes
  int histogram[2] = {0, 0};

  // Test each string in the array
  for (int i = 0; i < numStrings; i++) {
    // Check if the string is a palindrome
    int isPalindromeResult = isPalindrome(strings[i]);

    // Increment the corresponding histogram bin
    histogram[isPalindromeResult]++;
  }

  // Print the histogram
  printf("Histogram of palindromes and non-palindromes:\n");
  printf("Palindromes: %d\n", histogram[1]);
  printf("Non-palindromes: %d\n", histogram[0]);
}

// Main function
int main() {
  // Test the palindrome checker on a set of strings
  testPalindromeChecker();

  return 0;
}