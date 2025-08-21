//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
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

// Function to remove all non-alphabetic characters from a string
void remove_non_alphabetic(char *str) {
  int len = strlen(str);
  char new_str[len + 1];
  int j = 0;
  for (int i = 0; i < len; i++) {
    if (isalpha(str[i])) {
      new_str[j++] = str[i];
    }
  }
  new_str[j] = '\0';
  strcpy(str, new_str);
}

// Function to count the number of words in a string
int count_words(char *str) {
  int count = 0;
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    if (str[i] == ' ' && str[i - 1] != ' ') {
      count++;
    }
  }
  if (str[len - 1] != ' ') {
    count++;
  }
  return count;
}

// Function to count the number of spaces in a string
int count_spaces(char *str) {
  int count = 0;
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    if (str[i] == ' ') {
      count++;
    }
  }
  return count;
}

// Function to replace all spaces in a string with a specified character
void replace_spaces(char *str, char c) {
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    if (str[i] == ' ') {
      str[i] = c;
    }
  }
}

// Main function
int main() {
  char str[] = "Hello, world!";

  // Reverse the string
  reverse(str);
  printf("Reversed string: %s\n", str);

  // Remove all non-alphabetic characters from the string
  remove_non_alphabetic(str);
  printf("String with non-alphabetic characters removed: %s\n", str);

  // Count the number of words in the string
  int word_count = count_words(str);
  printf("Number of words in the string: %d\n", word_count);

  // Count the number of spaces in the string
  int space_count = count_spaces(str);
  printf("Number of spaces in the string: %d\n", space_count);

  // Replace all spaces in the string with a specified character
  replace_spaces(str, '-');
  printf("String with spaces replaced with '-': %s\n", str);

  return 0;
}