//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a function to check if a string contains any errors
int check_for_errors(char *input) {
  // Check if the input string is empty
  if (strlen(input) == 0) {
    printf("Error: Input string is empty\n");
    return 1;
  }

  // Check if the input string contains any invalid characters
  for (int i = 0; input[i] != '\0'; i++) {
    if (input[i] < ' ' || input[i] > '~') {
      printf("Error: Input string contains invalid character %c\n", input[i]);
      return 1;
    }
  }

  // If the input string is valid, return 0
  return 0;
}

int main(void) {
  char input[100];

  // Get the input string from the user
  printf("Enter a string: ");
  fgets(input, 100, stdin);

  // Check if the input string contains any errors
  if (check_for_errors(input)) {
    printf("Error: Input string contains errors\n");
    return 1;
  }

  // If the input string is valid, print a success message
  printf("Success: Input string is valid\n");

  // Recursively call the program with the remaining input string
  char *remaining = input;
  while (*remaining != '\0') {
    remaining++;
  }
  remaining--;
  check_for_errors(remaining);

  return 0;
}