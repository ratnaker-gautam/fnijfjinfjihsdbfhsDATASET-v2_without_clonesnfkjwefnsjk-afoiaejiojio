//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a string
#define MAX_STR_LEN 1024

// Function to reverse a string
void reverse_str(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }
}

// Function to remove duplicate characters from a string
void remove_duplicates(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    for (int j = i + 1; j < len; j++) {
      if (str[i] == str[j]) {
        for (int k = j; k < len - 1; k++) {
          str[k] = str[k + 1];
        }
        len--;
        j--;
      }
    }
  }
}

// Function to count the number of vowels in a string
int count_vowels(char *str) {
  int len = strlen(str);
  int count = 0;
  for (int i = 0; i < len; i++) {
    char c = str[i];
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
      count++;
    }
  }
  return count;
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

// Function to find the longest substring without repeating characters
int longest_substring(char *str) {
  int len = strlen(str);
  int max_len = 0;
  int start = 0;
  int end = 0;
  int char_map[256] = {0};
  for (int i = 0; i < len; i++) {
    if (char_map[str[i]] == 0) {
      char_map[str[i]] = 1;
      end++;
      if (end - start > max_len) {
        max_len = end - start;
      }
    } else {
      while (char_map[str[i]] > 0) {
        char_map[str[start]]--;
        start++;
      }
      char_map[str[i]] = 1;
      end++;
    }
  }
  return max_len;
}

int main() {
  // Example string
  char str[] = "Hello, World!";

  // Reverse the string
  reverse_str(str);
  printf("Reversed string: %s\n", str);

  // Remove duplicate characters from the string
  remove_duplicates(str);
  printf("String with duplicates removed: %s\n", str);

  // Count the number of vowels in the string
  int num_vowels = count_vowels(str);
  printf("Number of vowels: %d\n", num_vowels);

  // Check if the string is a palindrome
  int is_pal = is_palindrome(str);
  if (is_pal) {
    printf("The string is a palindrome.\n");
  } else {
    printf("The string is not a palindrome.\n");
  }

  // Find the longest substring without repeating characters
  int max_len = longest_substring(str);
  printf("Longest substring without repeating characters: %d\n", max_len);

  return 0;
}