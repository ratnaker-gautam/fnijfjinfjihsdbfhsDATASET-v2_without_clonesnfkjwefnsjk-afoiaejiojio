//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Define the happy face constants
#define HAPPY_FACE ":-)"
#define SAD_FACE ":(("

// Define the program name
#define PROGRAM_NAME "HappySyntax"

// Define the function to check if the input is a valid C syntax
int is_valid_c_syntax(char* input) {
  // Check if the input is a string
  if (strlen(input) == 0) {
    return 0;
  }

  // Check if the first character is a letter or an underscore
  if (!isalpha(input[0]) && input[0] != '_') {
    return 0;
  }

  // Check if the input contains any invalid characters
  for (int i = 1; input[i] != '\0'; i++) {
    if (!isalnum(input[i]) && input[i] != ' ') {
      return 0;
    }
  }

  return 1;
}

// Define the function to print a happy face
void print_happy_face(void) {
  printf("%s\n", HAPPY_FACE);
}

// Define the function to print a sad face
void print_sad_face(void) {
  printf("%s\n", SAD_FACE);
}

int main(void) {
  // Welcome message
  printf("Welcome to %s!\n", PROGRAM_NAME);

  // Ask the user for input
  printf("Enter a C syntax to check: ");
  char input[100];
  fgets(input, 100, stdin);

  // Check if the input is a valid C syntax
  if (is_valid_c_syntax(input)) {
    // Print a happy face if the input is valid
    print_happy_face();
    printf("Your input is valid C syntax!\n");
  } else {
    // Print a sad face if the input is invalid
    print_sad_face();
    printf("Your input is not valid C syntax :(\n");
  }

  return 0;
}