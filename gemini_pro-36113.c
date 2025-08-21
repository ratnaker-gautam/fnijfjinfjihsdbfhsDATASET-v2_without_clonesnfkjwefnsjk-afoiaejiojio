//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function to securely copy a string into a buffer
int secure_strcpy(char *dest, const char *src) {
  // Check if the destination buffer is large enough
  if (strlen(src) >= BUFFER_SIZE) {
    return -1;
  }

  // Copy the string into the buffer, ensuring null termination
  strncpy(dest, src, BUFFER_SIZE - 1);
  dest[BUFFER_SIZE - 1] = '\0';

  return 0;
}

int main() {
  // Declare a buffer for the user input
  char input_buffer[BUFFER_SIZE];

  // Prompt the user for input
  printf("Enter a string: ");

  // Read the input into the buffer
  fgets(input_buffer, BUFFER_SIZE, stdin);

  // Remove the newline character from the end of the input
  input_buffer[strcspn(input_buffer, "\n")] = '\0';

  // Declare a buffer for the sanitized input
  char sanitized_buffer[BUFFER_SIZE];

  // Sanitize the input by removing any potentially malicious characters
  for (int i = 0; i < strlen(input_buffer); i++) {
    if (!isalnum(input_buffer[i]) && input_buffer[i] != ' ') {
      input_buffer[i] = '\0';
      break;
    }
  }

  // Copy the sanitized input into the sanitized buffer
  secure_strcpy(sanitized_buffer, input_buffer);

  // Print the sanitized input
  printf("Sanitized input: %s\n", sanitized_buffer);

  return 0;
}