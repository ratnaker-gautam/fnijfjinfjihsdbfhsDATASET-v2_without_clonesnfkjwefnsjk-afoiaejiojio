//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

int main() {
  char input[MAX_INPUT_SIZE];
  char sanitized[MAX_INPUT_SIZE];
  int i, j;

  printf("Enter your input: ");
  fgets(input, MAX_INPUT_SIZE, stdin);

  // Remove leading and trailing whitespace
  for (i = 0; input[i] != '\0'; i++) {
    if (input[i] != ' ' && input[i] != '\t' && input[i] != '\n') {
      break;
    }
  }
  for (j = strlen(input) - 1; j >= 0; j--) {
    if (input[j] != ' ' && input[j] != '\t' && input[j] != '\n') {
      break;
    }
  }
  input[j + 1] = '\0';

  // Remove HTML tags
  for (i = 0, j = 0; input[i] != '\0'; i++) {
    if (input[i] == '<') {
      while (input[i] != '>' && input[i] != '\0') {
        i++;
      }
    } else {
      sanitized[j++] = input[i];
    }
  }
  sanitized[j] = '\0';

  // Remove special characters
  for (i = 0, j = 0; sanitized[i] != '\0'; i++) {
    if (sanitized[i] >= 'a' && sanitized[i] <= 'z') {
      sanitized[j++] = sanitized[i];
    } else if (sanitized[i] >= 'A' && sanitized[i] <= 'Z') {
      sanitized[j++] = sanitized[i];
    } else if (sanitized[i] >= '0' && sanitized[i] <= '9') {
      sanitized[j++] = sanitized[i];
    } else if (sanitized[i] == '.' || sanitized[i] == ',') {
      sanitized[j++] = sanitized[i];
    } else if (sanitized[i] == ' ') {
      sanitized[j++] = sanitized[i];
    }
  }
  sanitized[j] = '\0';

  // Print the sanitized input
  printf("Sanitized input: %s\n", sanitized);

  return 0;
}