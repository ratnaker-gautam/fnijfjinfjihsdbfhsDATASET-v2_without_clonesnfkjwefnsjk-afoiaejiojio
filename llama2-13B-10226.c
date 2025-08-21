//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024

int main() {
  int i, j, k;
  char str[MAX_LENGTH];
  char *p;
  int count = 0;

  printf("Welcome to the Surprised C Error Handling Program!\n");

  // Initialize the input buffer
  printf("Enter a string: ");
  fgets(str, MAX_LENGTH, stdin);

  // Check if the input is empty
  if (str[0] == '\0') {
    printf("Whoa, that's a blank input! Let me check...\n");
    printf("Error: No input provided! Please try again...\n");
    return 1;
  }

  // Check if the input is too long
  if (strlen(str) > MAX_LENGTH) {
    printf("Whoa, that's a long input! Let me check...\n");
    printf("Error: Input too long! Maximum length is %d characters\n", MAX_LENGTH);
    return 1;
  }

  // Check if the input contains invalid characters
  for (p = str; *p != '\0'; p++) {
    if (*p < '0' || *p > 'z') {
      printf("Whoa, that's an invalid character! Let me check...\n");
      printf("Error: Input contains invalid characters. Please try again...\n");
      return 1;
    }
  }

  // Check if the input is a palindrome
  for (i = 0; i < strlen(str); i++) {
    for (j = i + 1; j < strlen(str); j++) {
      if (str[i] != str[j]) {
        break;
      }
    }
    if (j == strlen(str)) {
      printf("Whoa, that's a palindrome! Nice one! \n");
      count++;
    }
  }

  // Check if the input contains a substring
  for (i = 0; i < strlen(str); i++) {
    for (j = i + 1; j < strlen(str); j++) {
      if (str[i] == str[j]) {
        count++;
        break;
      }
    }
  }

  // Print the results
  printf("Results:\n");
  printf("Palindromes found: %d\n", count);
  printf("Invalid characters found: None\n");

  return 0;
}