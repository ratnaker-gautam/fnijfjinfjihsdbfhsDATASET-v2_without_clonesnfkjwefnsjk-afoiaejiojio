//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a user input string.
#define MAX_INPUT_LENGTH 1024

// Define the allowed characters for user input.
char allowed_chars[] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', ' ', '.', ',', '!', '?', '-', '_'};

// Define the number of allowed characters.
#define NUM_ALLOWED_CHARS (sizeof(allowed_chars) / sizeof(allowed_chars[0]))

// Function to sanitize user input.
char *sanitize_input(char *input) {
  // Allocate memory for the sanitized input string.
  char *sanitized_input = malloc(MAX_INPUT_LENGTH * sizeof(char));

  // Check if memory allocation was successful.
  if (sanitized_input == NULL) {
    return NULL;
  }

  // Initialize the sanitized input string to the empty string.
  sanitized_input[0] = '\0';

  // Loop through the input string.
  for (int i = 0; i < strlen(input); i++) {
    // Check if the current character is allowed.
    int found = 0;
    for (int j = 0; j < NUM_ALLOWED_CHARS; j++) {
      if (input[i] == allowed_chars[j]) {
        found = 1;
        break;
      }
    }

    // If the current character is allowed, add it to the sanitized input string.
    if (found) {
      strcat(sanitized_input, &input[i]);
    }
  }

  // Return the sanitized input string.
  return sanitized_input;
}

// Main function.
int main() {
  // Get user input.
  char input[MAX_INPUT_LENGTH];
  printf("Enter your input: ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Sanitize user input.
  char *sanitized_input = sanitize_input(input);

  // Check if user input was sanitized successfully.
  if (sanitized_input == NULL) {
    printf("Error: Could not sanitize user input.\n");
    return EXIT_FAILURE;
  }

  // Print the sanitized input.
  printf("Sanitized input: %s\n", sanitized_input);

  // Free the memory allocated for the sanitized input string.
  free(sanitized_input);

  return EXIT_SUCCESS;
}