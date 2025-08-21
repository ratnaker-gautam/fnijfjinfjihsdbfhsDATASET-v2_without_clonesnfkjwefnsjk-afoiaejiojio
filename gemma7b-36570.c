//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: careful
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void sanitize_user_input(char *buffer) {
  char *p = buffer;
  char *end = buffer + MAX_BUFFER_SIZE;

  // Remove leading and trailing whitespace
  while (p < end && isspace(*p)) {
    *p = '\0';
    p++;
  }

  // Convert to lowercase
  while (p < end) {
    *p = tolower(*p);
    p++;
  }

  // Remove control characters
  while (p < end && iscntrl(*p)) {
    *p = '\0';
    p++;
  }

  // Normalize whitespace
  char *q = buffer;
  while (p < end) {
    if (*p == ' ') {
      while (q < p && *q != ' ') {
        *q = ' ';
        q++;
      }
      *q = ' ';
    } else {
      *q = *p;
      q++;
    }
  }

  // Return the sanitized buffer
  return buffer;
}

int main() {
  char buffer[MAX_BUFFER_SIZE];

  printf("Enter a message: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  sanitize_user_input(buffer);

  printf("Sanitized message: %s", buffer);

  return 0;
}