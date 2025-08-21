//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

// Function to sanitize user input
char* sanitize_input(char* input) {
  // Allocate memory for the sanitized input
  char* sanitized_input = malloc(MAX_INPUT_SIZE);
  if (sanitized_input == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for sanitized input.\n");
    return NULL;
  }

  // Copy the input into the sanitized input buffer
  strncpy(sanitized_input, input, MAX_INPUT_SIZE);

  // Replace any malicious characters with safe characters
  for (int i = 0; i < strlen(sanitized_input); i++) {
    if (sanitized_input[i] == '<') {
      sanitized_input[i] = '&lt;';
    } else if (sanitized_input[i] == '>') {
      sanitized_input[i] = '&gt;';
    } else if (sanitized_input[i] == '&') {
      sanitized_input[i] = '&amp;';
    } else if (sanitized_input[i] == '"') {
      sanitized_input[i] = '&quot;';
    } else if (sanitized_input[i] == '\'') {
      sanitized_input[i] = '&apos;';
    }
  }

  // Return the sanitized input
  return sanitized_input;
}

int main() {
  // Get user input
  char input[MAX_INPUT_SIZE];
  printf("Enter your input: ");
  fgets(input, MAX_INPUT_SIZE, stdin);

  // Sanitize the user input
  char* sanitized_input = sanitize_input(input);
  if (sanitized_input == NULL) {
    fprintf(stderr, "Error: Could not sanitize input.\n");
    return EXIT_FAILURE;
  }

  // Print the sanitized input
  printf("Sanitized input: %s\n", sanitized_input);

  // Free the memory allocated for the sanitized input
  free(sanitized_input);

  return EXIT_SUCCESS;
}