//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024

int main(void) {
  char input[MAX_INPUT_LENGTH];
  int i;

  printf("Enter a string: ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Remove leading and trailing whitespace
  for (i = 0; input[i] != '\0'; i++) {
    if (!isspace(input[i])) {
      break;
    }
  }
  for (i = strlen(input) - 1; i >= 0; i--) {
    if (!isspace(input[i])) {
      input[i + 1] = '\0';
      break;
    }
  }

  // Check for invalid characters
  for (i = 0; input[i] != '\0'; i++) {
    if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '_' && input[i] != '-') {
      printf("Invalid character '%c' found in input.\n", input[i]);
      return EXIT_FAILURE;
    }
  }

  // Trim duplicate spaces
  for (i = 0; input[i] != '\0'; i++) {
    if (input[i] == ' ' && input[i + 1] == ' ') {
      memmove(&input[i], &input[i + 1], strlen(input) - i);
    }
  }

  // Check for empty string
  if (strlen(input) == 0) {
    printf("Empty string entered.\n");
    return EXIT_FAILURE;
  }

  // Print the sanitized string
  printf("Sanitized string: %s\n", input);

  return EXIT_SUCCESS;
}