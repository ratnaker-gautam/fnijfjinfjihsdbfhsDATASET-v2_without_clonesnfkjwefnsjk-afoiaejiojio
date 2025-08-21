//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverse_string(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    if (str[i] != str[len - i - 1]) {
      return 0;
    }
  }
  return 1;
}

// Function to count the number of vowels in a string
int count_vowels(char *str) {
  int count = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    char ch = str[i];
    if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
      count++;
    } else if (ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U') {
      count++;
    }
  }
  return count;
}

// Function to find the longest word in a string
char *find_longest_word(char *str) {
  char *longest_word = NULL;
  int max_len = 0;
  char *start = str;
  while (*str != '\0') {
    if (*str == ' ' || *str == '\n' || *str == '\t') {
      int len = str - start;
      if (len > max_len) {
        max_len = len;
        longest_word = start;
      }
      start = str + 1;
    }
    str++;
  }
  int len = str - start;
  if (len > max_len) {
    max_len = len;
    longest_word = start;
  }
  return longest_word;
}

// Function to find the most frequent character in a string
char find_most_frequent_character(char *str) {
  int count[256] = {0};
  for (int i = 0; str[i] != '\0'; i++) {
    count[str[i]]++;
  }
  char most_frequent_character = '\0';
  int max_count = 0;
  for (int i = 0; i < 256; i++) {
    if (count[i] > max_count) {
      max_count = count[i];
      most_frequent_character = i;
    }
  }
  return most_frequent_character;
}

int main() {
  char str[] = "Hello, world!";

  printf("Original string: %s\n", str);

  // Reverse the string
  reverse_string(str);
  printf("Reversed string: %s\n", str);

  // Check if the string is a palindrome
  if (is_palindrome(str)) {
    printf("The string is a palindrome\n");
  } else {
    printf("The string is not a palindrome\n");
  }

  // Count the number of vowels in the string
  int vowel_count = count_vowels(str);
  printf("Number of vowels in the string: %d\n", vowel_count);

  // Find the longest word in the string
  char *longest_word = find_longest_word(str);
  printf("Longest word in the string: %s\n", longest_word);

  // Find the most frequent character in the string
  char most_frequent_character = find_most_frequent_character(str);
  printf("Most frequent character in the string: %c\n", most_frequent_character);

  return 0;
}