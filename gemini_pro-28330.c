//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: imaginative
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Function to reverse a string using recursion
char *reverse(char *str) {
  // Base case: if the string is empty or has only one character, return the string
  if (*str == '\0' || *(str + 1) == '\0') {
    return str;
  }

  // Recursive case: reverse the rest of the string and append the first character to the end
  char *reversed_tail = reverse(str + 1);
  *reversed_tail = *str;
  *(reversed_tail + 1) = '\0';
  return reversed_tail;
}

// Function to print a string backwards using recursion
void print_backwards(char *str) {
  // Base case: if the string is empty, return
  if (*str == '\0') {
    return;
  }

  // Recursive case: print the rest of the string backwards and then print the first character
  print_backwards(str + 1);
  printf("%c", *str);
}

// Driver code to test the reverse and print_backwards functions
int main() {
  char str[] = "Hello, world!";

  // Reverse the string using recursion
  char *reversed_str = reverse(str);

  // Print the original string
  printf("Original string: %s\n", str);

  // Print the reversed string
  printf("Reversed string: %s\n", reversed_str);

  // Print the string backwards using recursion
  printf("String printed backwards: ");
  print_backwards(str);
  printf("\n");

  return 0;
}