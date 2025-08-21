//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum input size
#define MAX_INPUT_SIZE 1024

// Define the allowed characters for input
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 "

// Function to sanitize user input
char *sanitize_input(char *input) {
  // Allocate memory for the sanitized input
  char *sanitized_input = malloc(MAX_INPUT_SIZE);
  if (sanitized_input == NULL) {
    // Handle memory allocation error
    perror("malloc");
    return NULL;
  }

  // Copy the first character of the input to the sanitized input
  sanitized_input[0] = input[0];

  // Iterate over the remaining characters in the input
  for (int i = 1; i < strlen(input); i++) {
    // Check if the current character is allowed
    if (strchr(ALLOWED_CHARACTERS, input[i]) != NULL) {
      // Append the current character to the sanitized input
      strcat(sanitized_input, &input[i]);
    }
  }

  // Return the sanitized input
  return sanitized_input;
}

// Main function
int main() {
  // Get user input
  char input[MAX_INPUT_SIZE];
  printf("Enter your input: ");
  fgets(input, MAX_INPUT_SIZE, stdin);

  // Sanitize the user input
  char *sanitized_input = sanitize_input(input);
  if (sanitized_input == NULL) {
    // Handle sanitization error
    perror("sanitize_input");
    return EXIT_FAILURE;
  }

  // Print the sanitized input
  printf("Sanitized input: %s", sanitized_input);

  // Free the allocated memory
  free(sanitized_input);

  return EXIT_SUCCESS;
}