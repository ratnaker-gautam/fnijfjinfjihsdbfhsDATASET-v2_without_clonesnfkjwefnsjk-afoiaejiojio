//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to parse a C syntax expression
void parse_expression(char *str) {
  // Tokenize the input string into a list of keywords and operands
  char *token = strtok(str, " ");
  char *next_token = NULL;
  char keywords[50];
  char operands[50];

  // Initialize the keyword and operand lists
  memset(keywords, 0, sizeof(keywords));
  memset(operands, 0, sizeof(operands));

  // Parse the input string
  while (token != NULL) {
    // Check if the current token is a keyword
    if (strcmp(token, "if") == 0 || strcmp(token, "else") == 0 ||
        strcmp(token, "while") == 0 || strcmp(token, "for") == 0) {
      // Add the keyword to the list of keywords
      strcat(keywords, token);
    } else if (strcmp(token, "(") == 0 || strcmp(token, ")") == 0 ||
               strcmp(token, ";") == 0) {
      // Add the token to the list of operands
      strcat(operands, token);
    } else {
      // Check if the current token is a number
      int num = atoi(token);
      if (num != 0) {
        // Add the number to the list of operands
        strcat(operands, token);
      }
    }

    // Get the next token
    token = next_token = strtok(NULL, " ");
  }

  // Print the lists of keywords and operands
  printf("Keywords: %s\n", keywords);
  printf("Operands: %s\n", operands);
}

int main() {
  char str[100];

  // Get the input string from the user
  printf("Enter a C syntax expression: ");
  fgets(str, 100, stdin);

  // Parse the input string
  parse_expression(str);

  return 0;
}