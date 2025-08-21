//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a function to reverse a string recursively
char *reverseString(char *str) {
  // If the string is empty or contains only one character, return the string
  if (*str == '\0' || *(str + 1) == '\0') {
    return str;
  }

  // Recursively reverse the rest of the string
  char *reversedRest = reverseString(str + 1);

  // Swap the first and last characters of the string
  char temp = *str;
  *str = *(reversedRest + strlen(reversedRest) - 1);
  *(reversedRest + strlen(reversedRest) - 1) = temp;

  // Return the reversed string
  return reversedRest;
}

// Define a function to print a string in a spiral pattern
void printSpiral(char *str) {
  // Get the length of the string
  int len = strlen(str);

  // Define the dimensions of the spiral
  int rows = (int)sqrt(len);
  int cols = (int)ceil((double)len / rows);

  // Create a 2D array to store the spiral
  char spiral[rows][cols];

  // Initialize the spiral with spaces
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      spiral[i][j] = ' ';
    }
  }

  // Fill the spiral with the characters from the string
  int index = 0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (index < len) {
        spiral[i][j] = str[index];
        index++;
      }
    }
  }

  // Print the spiral
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%c", spiral[i][j]);
    }
    printf("\n");
  }
}

// Define a function to check if a string is a palindrome recursively
int isPalindrome(char *str) {
  // If the string is empty or contains only one character, it is a palindrome
  if (*str == '\0' || *(str + 1) == '\0') {
    return 1;
  }

  // If the first and last characters of the string are not equal, it is not a palindrome
  if (*str != *(str + strlen(str) - 1)) {
    return 0;
  }

  // Recursively check if the rest of the string is a palindrome
  return isPalindrome(str + 1);
}

// Define a function to count the number of vowels in a string recursively
int countVowels(char *str) {
  // If the string is empty, return 0
  if (*str == '\0') {
    return 0;
  }

  // If the first character of the string is a vowel, increment the count
  int count = 0;
  if (*str == 'a' || *str == 'e' || *str == 'i' || *str == 'o' || *str == 'u' ||
      *str == 'A' || *str == 'E' || *str == 'I' || *str == 'O' || *str == 'U') {
    count++;
  }

  // Recursively count the number of vowels in the rest of the string
  count += countVowels(str + 1);

  // Return the total count of vowels
  return count;
}

// Define a function to find the longest word in a string recursively
char *findLongestWord(char *str) {
  // If the string is empty, return an empty string
  if (*str == '\0') {
    return "";
  }

  // If the first character of the string is a space, skip it
  if (*str == ' ') {
    return findLongestWord(str + 1);
  }

  // Find the length of the current word
  int len = 0;
  while (*(str + len) != ' ' && *(str + len) != '\0') {
    len++;
  }

  // Recursively find the longest word in the rest of the string
  char *longestWord = findLongestWord(str + len);

  // If the current word is longer than the longest word found so far, return the current word
  if (len > strlen(longestWord)) {
    return str;
  }

  // Otherwise, return the longest word found so far
  return longestWord;
}

int main() {
  // Define a string
  char str[] = "Hello, world!";

  // Reverse the string
  char *reversedString = reverseString(str);
  printf("Reversed string: %s\n", reversedString);

  // Print the string in a spiral pattern
  printf("Spiral pattern:\n");
  printSpiral(str);

  // Check if the string is a palindrome
  int isPalindromeResult = isPalindrome(str);
  printf("Is the string a palindrome? %s\n", isPalindromeResult ? "Yes" : "No");

  // Count the number of vowels in the string
  int vowelCount = countVowels(str);
  printf("Number of vowels: %d\n", vowelCount);

  // Find the longest word in the string
  char *longestWord = findLongestWord(str);
  printf("Longest word: %s\n", longestWord);

  return 0;
}