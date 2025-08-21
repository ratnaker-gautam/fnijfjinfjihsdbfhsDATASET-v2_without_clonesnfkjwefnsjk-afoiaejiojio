//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum input length.
#define MAX_INPUT_LENGTH 1024

// Define the list of allowed characters.
const char *allowed_characters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to sanitize user input.
char *sanitize_input(char *input) {
  // Check if the input is NULL.
  if (input == NULL) {
    return NULL;
  }

  // Check if the input is empty.
  if (strlen(input) == 0) {
    return NULL;
  }

  // Check if the input is too long.
  if (strlen(input) > MAX_INPUT_LENGTH) {
    return NULL;
  }

  // Create a new string to store the sanitized input.
  char *sanitized_input = malloc(strlen(input) + 1);
  if (sanitized_input == NULL) {
    return NULL;
  }

  // Copy the first character of the input to the sanitized input.
  sanitized_input[0] = input[0];

  // Loop through the remaining characters of the input.
  for (int i = 1; i < strlen(input); i++) {
    // Check if the character is allowed.
    bool is_allowed = false;
    for (int j = 0; j < strlen(allowed_characters); j++) {
      if (input[i] == allowed_characters[j]) {
        is_allowed = true;
        break;
      }
    }

    // If the character is allowed, copy it to the sanitized input.
    if (is_allowed) {
      sanitized_input[i] = input[i];
    }
  }

  // Add the null terminator to the sanitized input.
  sanitized_input[strlen(input)] = '\0';

  // Return the sanitized input.
  return sanitized_input;
}

// Main function.
int main() {
  // Get the user input.
  char *input = NULL;
  size_t input_length = 0;
  getline(&input, &input_length, stdin);

  // Sanitize the user input.
  char *sanitized_input = sanitize_input(input);

  // Print the sanitized input.
  printf("%s\n", sanitized_input);

  // Free the memory allocated for the user input.
  free(input);

  // Free the memory allocated for the sanitized input.
  free(sanitized_input);

  return 0;
}