//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void sanitize_user_input(char *buffer) {
  char *p = buffer;
  char *end = buffer + MAX_BUFFER_SIZE;

  // Strip leading and trailing whitespace
  while (p < end && isspace(*p)) {
    p++;
  }

  // Normalize whitespace
  while (p < end && *p) {
    if (*p == ' ') {
      *p = '_';
    } else if (*p == '\t') {
      *p = '_';
    }
    p++;
  }

  // Remove special characters
  while (p < end && strchr("!@#$%^&*()" , *p)) {
    *p = '_';
    p++;
  }

  // Trim trailing whitespace
  while (p > buffer && isspace(*(p - 1))) {
    p--;
  }

  *p = '\0';
}

int main() {
  char buffer[MAX_BUFFER_SIZE] = "";

  // Get user input
  printf("Enter text: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Sanitize user input
  sanitize_user_input(buffer);

  // Print sanitized text
  printf("Sanitized text: %s\n", buffer);

  return 0;
}