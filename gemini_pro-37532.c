//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024

int main() {
  char input[MAX_INPUT_LENGTH];
  int input_length;
  int i;

  // Get input from the user
  printf("Enter your input: ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Get the length of the input
  input_length = strlen(input);

  // Check for invalid characters in the input
  for (i = 0; i < input_length; i++) {
    if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '\n') {
      printf("Invalid character detected: '%c'\n", input[i]);
      return 1;
    }
  }

  // Check for input that is too long
  if (input_length > MAX_INPUT_LENGTH) {
    printf("Input is too long. Maximum length is %d characters.\n", MAX_INPUT_LENGTH);
    return 1;
  }

  // Check for input that is empty
  if (input_length == 0) {
    printf("Input is empty.\n");
    return 1;
  }

  // Sanitize the input by removing any leading or trailing whitespace
  for (i = 0; i < input_length; i++) {
    if (input[i] == ' ' || input[i] == '\n') {
      input[i] = '\0';
      input_length--;
    } else {
      break;
    }
  }

  // Print the sanitized input
  printf("Sanitized input: %s\n", input);

  return 0;
}