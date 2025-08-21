//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Define the maximum length of the input string
#define MAX_INPUT_LENGTH 100

// Declare the input string and its length
char input_string[MAX_INPUT_LENGTH + 1];
int input_length = 0;

// Declare the sanitized string
char sanitized_string[MAX_INPUT_LENGTH + 1];

// Declare the input validation function
int validate_input(char *input_string);

int main() {
  // Prompt the user to enter a string
  printf("Enter a string: ");

  // Read the input string from the console
  fgets(input_string, MAX_INPUT_LENGTH + 1, stdin);

  // Calculate the length of the input string
  input_length = strlen(input_string);

  // Validate the input string
  if (!validate_input(input_string)) {
    printf("Invalid input string. Please enter a valid string.\n");
    return 1;
  }

  // Sanitize the input string
  int sanitized_length = 0;
  for (int i = 0; i < input_length; i++) {
    // Check if the character is valid
    if (isalpha(input_string[i]) || isspace(input_string[i])) {
      // Add the character to the sanitized string
      sanitized_string[sanitized_length++] = input_string[i];
    }
  }

  // Null-terminate the sanitized string
  sanitized_string[sanitized_length] = '\0';

  // Print the sanitized string
  printf("Sanitized string: %s\n", sanitized_string);

  return 0;
}

int validate_input(char *input_string) {
  // Check if the input string is empty
  if (input_string == NULL || input_string[0] == '\0') {
    return 0;
  }

  // Check if the input string contains any invalid characters
  for (int i = 0; i < input_length; i++) {
    if (!isalpha(input_string[i]) && !isspace(input_string[i])) {
      return 0;
    }
  }

  // The input string is valid
  return 1;
}