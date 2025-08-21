//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: portable
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of the input string.
#define MAX_INPUT_LENGTH 1024

// Define the characters that are allowed in the input string.
const char *ALLOWED_CHARACTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-";

// Define the error messages that will be displayed to the user.
const char *INVALID_INPUT_ERROR_MESSAGE = "Invalid input. Please enter a valid input.";
const char *TOO_LONG_INPUT_ERROR_MESSAGE = "Input is too long. Please enter a shorter input.";

// Define the function that will sanitize the input string.
char *sanitize_input(char *input) {
  // Check if the input string is too long.
  if (strlen(input) > MAX_INPUT_LENGTH) {
    fprintf(stderr, "%s%s\n", ANSI_COLOR_RED, TOO_LONG_INPUT_ERROR_MESSAGE);
    return NULL;
  }

  // Create a new string to store the sanitized input.
  char *sanitized_input = malloc(strlen(input) + 1);
  if (sanitized_input == NULL) {
    fprintf(stderr, "%s%s\n", ANSI_COLOR_RED, "Error allocating memory for sanitized input.");
    return NULL;
  }

  // Copy the input string to the sanitized input string.
  strcpy(sanitized_input, input);

  // Iterate over the characters in the sanitized input string.
  for (int i = 0; i < strlen(sanitized_input); i++) {
    // Check if the character is not allowed in the input string.
    if (strchr(ALLOWED_CHARACTERS, sanitized_input[i]) == NULL) {
      // Replace the character with a space.
      sanitized_input[i] = ' ';
    }
  }

  // Convert the sanitized input string to lowercase.
  for (int i = 0; i < strlen(sanitized_input); i++) {
    sanitized_input[i] = tolower(sanitized_input[i]);
  }

  // Return the sanitized input string.
  return sanitized_input;
}


int main() {
   // Ask the user to enter a string.
  printf("Enter a string: ");
  char input[MAX_INPUT_LENGTH];
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Sanitize the input string.
  char *sanitized_input = sanitize_input(input);

  // Print the sanitized input string with blue color.
  printf("Sanitized input: %s%s" ANSI_COLOR_RESET "\n", ANSI_COLOR_BLUE, sanitized_input);

  // Free the memory allocated for the sanitized input string.
  free(sanitized_input);

  return 0;
}