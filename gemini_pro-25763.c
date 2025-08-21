//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a macro to check if a character is alphanumeric
#define IS_ALNUM(c) (((c) >= '0' && (c) <= '9') || ((c) >= 'a' && (c) <= 'z') || ((c) >= 'A' && (c) <= 'Z'))

// Define a macro to check if a character is a whitespace character
#define IS_WHITESPACE(c) ((c) == ' ' || (c) == '\t' || (c) == '\n' || (c) == '\r')

// Define a macro to check if a character is a special character
#define IS_SPECIAL(c) (!IS_ALNUM(c) && !IS_WHITESPACE(c))

// Define a function to recursively sanitize a string
char* sanitize_string(char* str) {
  // If the string is empty, return an empty string
  if (*str == '\0') {
    return strdup("");
  }

  // If the current character is not a special character, recursively sanitize the rest of the string
  if (!IS_SPECIAL(*str)) {
    return strcat(strdup(str), sanitize_string(str + 1));
  }

  // If the current character is a special character, skip it and recursively sanitize the rest of the string
  else {
    return sanitize_string(str + 1);
  }
}

// Define a function to test the sanitize_string function
void test_sanitize_string(char* str) {
  // Print the original string
  printf("Original string: %s\n", str);

  // Sanitize the string
  char* sanitized_str = sanitize_string(str);

  // Print the sanitized string
  printf("Sanitized string: %s\n", sanitized_str);

  // Free the memory allocated for the sanitized string
  free(sanitized_str);
}

// Define a main function
int main() {
  // Define a test string
  char* str = "This is a test string with special characters !@#$%^&*()_+=-`~";

  // Test the sanitize_string function
  test_sanitize_string(str);

  return 0;
}