//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sanitize_user_input(char *input) {
  // Remove all non-alphanumeric characters from the input.
  char *p = input;
  while (*p) {
    if (!isalnum(*p)) {
      *p = '\0';
    } else {
      p++;
    }
  }

  // Normalize the input to lowercase.
  char *q = input;
  while (*q) {
    *q = tolower(*q);
    q++;
  }

  // Trim the leading and trailing whitespace from the input.
  char *r = input;
  while (*r == ' ') {
    r++;
  }
  char *s = r;
  while (*s) {
    if (*s == ' ') {
      *s = '\0';
    } else {
      s++;
    }
  }

  // Return the sanitized input.
  return input;
}

int main() {
  char input[1024] = "";

  // Get the user input.
  printf("Please enter your input: ");
  fgets(input, 1024, stdin);

  // Sanitize the user input.
  sanitize_user_input(input);

  // Print the sanitized input.
  printf("Your sanitized input is: %s", input);

  return 0;
}