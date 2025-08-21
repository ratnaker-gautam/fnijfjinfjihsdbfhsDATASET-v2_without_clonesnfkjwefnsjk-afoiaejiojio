//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
  // Base case: If the string is empty or has only one character, it is a palindrome
  if (strlen(str) <= 1) {
    return 1;
  }

  // Recursive case: Check if the first and last characters of the string are the same
  if (str[0] == str[strlen(str) - 1]) {
    // Recursively check if the substring without the first and last characters is a palindrome
    return is_palindrome(str + 1);
  } else {
    // If the first and last characters are not the same, the string is not a palindrome
    return 0;
  }
}

// Function to generate all possible permutations of a string
void generate_permutations(char *str, int start, int end) {
  // Base case: If the start index is equal to the end index, the string is a permutation
  if (start == end) {
    printf("%s\n", str);
  } else {
    // Recursive case: Swap the start character with all other characters in the string
    for (int i = start; i <= end; i++) {
      char temp = str[start];
      str[start] = str[i];
      str[i] = temp;

      // Recursively generate all possible permutations of the string with the start character swapped
      generate_permutations(str, start + 1, end);

      // Swap the start character back to its original position
      str[i] = str[start];
      str[start] = temp;
    }
  }
}

// Function to generate all possible combinations of a string
void generate_combinations(char *str, int start, int end, int k) {
  // Base case: If the start index is greater than the end index, there are no more combinations
  if (start > end) {
    return;
  }

  // Recursive case: Generate all possible combinations of the string with the start character included
  for (int i = start; i <= end; i++) {
    printf("%s\n", str + i);

    // Recursively generate all possible combinations of the string with the start character excluded
    generate_combinations(str, i + 1, end, k);
  }
}

// Function to generate all possible subsets of a string
void generate_subsets(char *str, int start, int end) {
  // Base case: If the start index is greater than the end index, there are no more subsets
  if (start > end) {
    return;
  }

  // Recursive case: Generate all possible subsets of the string with the start character included
  printf("%s\n", str + start);

  // Recursively generate all possible subsets of the string with the start character excluded
  generate_subsets(str, start + 1, end);
}

int main() {
  // Example 1: Check if a string is a palindrome
  char str[] = "racecar";
  int result = is_palindrome(str);
  if (result) {
    printf("%s is a palindrome\n", str);
  } else {
    printf("%s is not a palindrome\n", str);
  }

  // Example 2: Generate all possible permutations of a string
  char str2[] = "abc";
  generate_permutations(str2, 0, strlen(str2) - 1);

  // Example 3: Generate all possible combinations of a string
  char str3[] = "xyz";
  generate_combinations(str3, 0, strlen(str3) - 1, 2);

  // Example 4: Generate all possible subsets of a string
  char str4[] = "abcd";
  generate_subsets(str4, 0, strlen(str4) - 1);

  return 0;
}