//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024

int main() {
  char input[MAX_INPUT_LENGTH];
  int i, j, k;

  printf("Enter your input: ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Remove any leading and trailing whitespace
  for (i = 0; input[i] != '\0'; i++) {
    if (input[i] == ' ' || input[i] == '\t' || input[i] == '\n') {
      for (j = i; input[j] != '\0'; j++) {
        input[j] = input[j + 1];
      }
      i--;
    }
  }

  // Remove any non-alphanumeric characters
  for (i = 0; input[i] != '\0'; i++) {
    if (!((input[i] >= 'a' && input[i] <= 'z') || (input[i] >= 'A' && input[i] <= 'Z') || (input[i] >= '0' && input[i] <= '9'))) {
      for (j = i; input[j] != '\0'; j++) {
        input[j] = input[j + 1];
      }
      i--;
    }
  }

  // Convert the input to lowercase
  for (i = 0; input[i] != '\0'; i++) {
    if (input[i] >= 'A' && input[i] <= 'Z') {
      input[i] += 32;
    }
  }

  // Remove any duplicate characters
  for (i = 0; input[i] != '\0'; i++) {
    for (j = i + 1; input[j] != '\0'; j++) {
      if (input[i] == input[j]) {
        for (k = j; input[k] != '\0'; k++) {
          input[k] = input[k + 1];
        }
        j--;
      }
    }
  }

  // Print the sanitized input
  printf("Sanitized input: %s\n", input);

  return 0;
}