//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 4096

void sanitize_user_input(char *buffer) {
  char *p = buffer;
  char *q = buffer;

  // Remove all control characters
  while (*p) {
    if ((*p >= '\0' && *p <= '\177') || (*p >= '\200' && *p <= '\uFFFF')) {
      *q = *p;
      q++;
    }
    p++;
  }

  // Normalize whitespace
  while (q - buffer > 0 && *(q - 1) == ' ') {
    *(q - 1) = ' ';
    q--;
  }

  // Remove trailing whitespace
  while (q - buffer > 0 && *(q - 1) == ' ') {
    *(q - 1) = '\0';
    q--;
  }

  // Limit buffer length to maximum size
  if (q - buffer > MAX_BUFFER_SIZE) {
    *q = '\0';
  }

  // Return sanitized buffer
  return;
}

int main() {
  char buffer[MAX_BUFFER_SIZE] = "";

  // Get user input
  printf("Enter a message: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Sanitize user input
  sanitize_user_input(buffer);

  // Print sanitized message
  printf("Sanitized message: %s", buffer);

  return 0;
}