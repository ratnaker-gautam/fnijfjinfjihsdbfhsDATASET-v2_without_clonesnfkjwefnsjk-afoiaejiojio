//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 1024

// Function to validate input string
// Returns 1 if input is valid, 0 otherwise
int validate_input(char *input) {
  // Check if input is empty
  if (strlen(input) == 0) {
    printf("Error: Input cannot be empty.\n");
    return 0;
  }

  // Check if input contains any special characters
  for (int i = 0; input[i] != '\0'; i++) {
    if (!isalnum(input[i]) && input[i] != '.' && input[i] != '_') {
      printf("Error: Input cannot contain special characters.\n");
      return 0;
    }
  }

  // Check if input starts with a digit
  if (isdigit(input[0])) {
    printf("Error: Input cannot start with a digit.\n");
    return 0;
  }

  // Check if input is too long
  if (strlen(input) > MAX_INPUT_LEN) {
    printf("Error: Input cannot be longer than %d characters.\n", MAX_INPUT_LEN);
    return 0;
  }

  // Input is valid
  return 1;
}

// Function to sanitize input string
// Replaces all invalid characters with underscores
void sanitize_input(char *input) {
  for (int i = 0; input[i] != '\0'; i++) {
    if (!isalnum(input[i]) && input[i] != '.' && input[i] != '_') {
      input[i] = '_';
    }
  }
}

int main() {
  // Get input from user
  char input[MAX_INPUT_LEN];
  printf("Enter input: ");
  fgets(input, MAX_INPUT_LEN, stdin);

  // Remove trailing newline character
  input[strcspn(input, "\n")] = 0;

  // Validate input
  if (!validate_input(input)) {
    printf("Invalid input.\n");
    return 1;
  }

  // Sanitize input
  sanitize_input(input);

  // Print sanitized input
  printf("Sanitized input: %s\n", input);

  return 0;
}