//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom error code for invalid input
#define INVALID_INPUT -1

// Define a maximum input size
#define MAX_INPUT_SIZE 1024

// Declare the sanitize_input function
int sanitize_input(char *input);

int main() {
  // Declare a variable to store the user input
  char input[MAX_INPUT_SIZE];

  // Get user input
  printf("Enter your input: ");
  fgets(input, MAX_INPUT_SIZE, stdin);

  // Sanitize the user input
  int result = sanitize_input(input);

  // Check if the input was valid
  if (result == INVALID_INPUT) {
    printf("Invalid input. Please try again.\n");
    return EXIT_FAILURE;
  }

  // Process the sanitized input
  printf("Sanitized input: %s\n", input);

  return EXIT_SUCCESS;
}

// Define the sanitize_input function
int sanitize_input(char *input) {
  // Remove leading and trailing whitespace
  size_t len = strlen(input);
  while (len > 0 && input[len - 1] == ' ') {
    input[len - 1] = '\0';
    len--;
  }
  while (*input == ' ') {
    input++;
    len--;
  }

  // Check if the input is empty
  if (len == 0) {
    return INVALID_INPUT;
  }

  // Check if the input contains any invalid characters
  for (size_t i = 0; i < len; i++) {
    if (!isalnum(input[i]) && input[i] != '_' && input[i] != '-') {
      return INVALID_INPUT;
    }
  }

  // The input is valid
  return 0;
}