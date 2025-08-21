//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum input size
#define MAX_INPUT_SIZE 1024

// Define the allowed characters
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789,.!?"

// Create a function to sanitize the user input
char *sanitize_input(char *input) {
  // Allocate memory for the sanitized input
  char *sanitized_input = malloc(MAX_INPUT_SIZE);

  // Check if memory was allocated successfully
  if (sanitized_input == NULL) {
    return NULL;
  }

  // Initialize the sanitized input string
  strcpy(sanitized_input, "");

  // Iterate over the input string
  for (int i = 0; i < strlen(input); i++) {
    // Check if the current character is allowed
    if (strchr(ALLOWED_CHARACTERS, input[i]) != NULL) {
      // If the character is allowed, add it to the sanitized input string
      strncat(sanitized_input, &input[i], 1);
    }
  }

  // Return the sanitized input string
  return sanitized_input;
}

int main() {
  // Declare the input string
  char input[MAX_INPUT_SIZE];

  // Prompt the user for input
  printf("Romeo: ");
  fgets(input, MAX_INPUT_SIZE, stdin);

  // Sanitize the input
  char *sanitized_input = sanitize_input(input);

  // Check if the input was sanitized successfully
  if (sanitized_input == NULL) {
    printf("Juliet: I cannot understand your words.\n");
    return EXIT_FAILURE;
  }

  // Print the sanitized input
  printf("Juliet: %s\n", sanitized_input);

  // Free the memory allocated for the sanitized input
  free(sanitized_input);

  return EXIT_SUCCESS;
}