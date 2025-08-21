//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Recursive function to reverse a string
char* reverse_string(char* str) {
  if (*str == '\0') {
    return str;
  } else {
    char* reversed_tail = reverse_string(str + 1);
    *reversed_tail++ = *str;
    *reversed_tail = '\0';
    return str;
  }
}

// Recursive function to count the number of vowels in a string
int count_vowels(char* str) {
  if (*str == '\0') {
    return 0;
  } else {
    int count = 0;
    if (*str == 'a' || *str == 'e' || *str == 'i' || *str == 'o' || *str == 'u' ||
        *str == 'A' || *str == 'E' || *str == 'I' || *str == 'O' || *str == 'U') {
      count = 1;
    }
    return count + count_vowels(str + 1);
  }
}

// Recursive function to find the longest substring without repeating characters
char* longest_substring(char* str) {
  if (*str == '\0') {
    return str;
  } else {
    char* longest_substring_tail = longest_substring(str + 1);
    int length_tail = strlen(longest_substring_tail);
    int i;
    for (i = 0; i < length_tail; i++) {
      if (*str == longest_substring_tail[i]) {
        return str + 1;
      }
    }
    *str = '\0';
    return str;
  }
}

// Recursive function to generate all permutations of a string
void permute_string(char* str, int start, int end) {
  if (start == end) {
    printf("%s\n", str);
  } else {
    int i;
    for (i = start; i <= end; i++) {
      char temp = str[start];
      str[start] = str[i];
      str[i] = temp;
      permute_string(str, start + 1, end);
      temp = str[start];
      str[start] = str[i];
      str[i] = temp;
    }
  }
}

int main() {
  // Example strings
  char str1[] = "Hello world";
  char str2[] = "abracadabra";
  char str3[] = "abcde";

  // Reverse a string
  char* reversed_str1 = reverse_string(str1);
  printf("Reversed string: %s\n", reversed_str1);

  // Count the number of vowels in a string
  int num_vowels = count_vowels(str2);
  printf("Number of vowels: %d\n", num_vowels);

  // Find the longest substring without repeating characters
  char* longest_substr = longest_substring(str3);
  printf("Longest substring without repeating characters: %s\n", longest_substr);

  // Generate all permutations of a string
  permute_string(str1, 0, strlen(str1) - 1);

  return 0;
}