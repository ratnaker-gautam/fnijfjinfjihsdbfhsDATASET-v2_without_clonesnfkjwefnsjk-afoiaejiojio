//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

void sanitize_user_input(char *buffer) {
  int i = 0;
  int length = 0;

  // Remove all non-ASCII characters
  while (buffer[i] != '\0') {
    if (!isalnum(buffer[i])) {
      buffer[i] = '\0';
    } else {
      length++;
    }

    i++;
  }

  // Normalize whitespace
  buffer[length] = '\0';
  i = 0;
  length = 0;

  while (buffer[i] != '\0') {
    if (isspace(buffer[i])) {
      buffer[i] = ' ';
    } else {
      length++;
    }

    i++;
  }

  // Convert to lowercase
  buffer[length] = '\0';
  i = 0;

  while (buffer[i] != '\0') {
    buffer[i] = tolower(buffer[i]);

    i++;
  }

  // Return the sanitized buffer
  return;
}

int main() {
  char buffer[MAX_BUFFER_SIZE];

  // Get user input
  printf("Enter a message: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Sanitize the user input
  sanitize_user_input(buffer);

  // Print the sanitized message
  printf("Sanitized message: %s", buffer);

  return 0;
}