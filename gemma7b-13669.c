//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void sanitize_user_input(char *buffer) {
  // Remove all non-ASCII characters
  char *p = buffer;
  while (*p) {
    if (*p < 32 || *p > 126) {
      *p = '\0';
    } else {
      p++;
    }
  }

  // Normalize whitespace
  char *q = buffer;
  while (*q) {
    if (*q == ' ') {
      *q = '\0';
    } else {
      q++;
    }
  }

  // Trim leading and trailing whitespace
  char *r = buffer;
  while (*r == ' ') {
    r++;
  }
  char *s = r;
  while (*s && *s != '\0') {
    *s = *r;
    r++;
    s++;
  }

  // Return the sanitized buffer
  return buffer;
}

int main() {
  char buffer[MAX_BUFFER_SIZE];

  // Get the user input
  printf("Enter a string: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Sanitize the user input
  sanitize_user_input(buffer);

  // Print the sanitized string
  printf("Sanitized string: %s\n", buffer);

  return 0;
}