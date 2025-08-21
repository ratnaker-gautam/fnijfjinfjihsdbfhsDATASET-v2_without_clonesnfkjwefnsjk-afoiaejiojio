//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the input buffer size.
#define INPUT_BUFFER_SIZE 1024

// Define the allowed characters for the input.
char allowed_chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

// Get a sanitized line of input from the user.
char *get_sanitized_input(void) {
  // Allocate memory for the input buffer.
  char *input_buffer = malloc(INPUT_BUFFER_SIZE);
  if (input_buffer == NULL) {
    fprintf(stderr, "Error: malloc failed.\n");
    exit(1);
  }

  // Get a line of input from the user.
  printf("Enter a line of input: ");
  fgets(input_buffer, INPUT_BUFFER_SIZE, stdin);

  // Remove the newline character from the input buffer.
  input_buffer[strcspn(input_buffer, "\n")] = '\0';

  // Sanitize the input buffer.
  for (int i = 0; i < strlen(input_buffer); i++) {
    if (strchr(allowed_chars, input_buffer[i]) == NULL) {
      input_buffer[i] = '_';
    }
  }

  // Return the sanitized input buffer.
  return input_buffer;
}

// Print the sanitized input to the console.
void print_sanitized_input(char *input) {
  printf("Sanitized input: %s\n", input);
}

// Main function.
int main(void) {
  // Get a sanitized line of input from the user.
  char *input = get_sanitized_input();

  // Print the sanitized input to the console.
  print_sanitized_input(input);

  // Free the memory allocated for the input buffer.
  free(input);

  return 0;
}