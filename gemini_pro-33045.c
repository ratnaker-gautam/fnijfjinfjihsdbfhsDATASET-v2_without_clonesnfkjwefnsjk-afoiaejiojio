//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum input length
#define MAX_INPUT_LENGTH 1024

// Define the allowed characters
char allowed_chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ";

// Function to sanitize user input
char* sanitize_input(char* input) {
  // Allocate memory for the sanitized input
  char* sanitized_input = malloc(MAX_INPUT_LENGTH);

  // Check if memory allocation was successful
  if (sanitized_input == NULL) {
    printf("Error: Could not allocate memory for sanitized input.\n");
    return NULL;
  }

  // Initialize the sanitized input to an empty string
  sanitized_input[0] = '\0';

  // Iterate over the input string
  for (int i = 0; i < strlen(input); i++) {
    // Check if the current character is allowed
    if (strchr(allowed_chars, input[i]) != NULL) {
      // Append the character to the sanitized input
      strncat(sanitized_input, &input[i], 1);
    }
  }

  // Return the sanitized input
  return sanitized_input;
}

// Main function
int main() {
  // Get user input
  char input[MAX_INPUT_LENGTH];
  printf("Enter your input: ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Sanitize the user input
  char* sanitized_input = sanitize_input(input);

  // Check if the user input was sanitized successfully
  if (sanitized_input == NULL) {
    printf("Error: Could not sanitize input.\n");
    return EXIT_FAILURE;
  }

  // Print the sanitized input
  printf("Sanitized input: %s\n", sanitized_input);

  // Free the allocated memory
  free(sanitized_input);

  return EXIT_SUCCESS;
}