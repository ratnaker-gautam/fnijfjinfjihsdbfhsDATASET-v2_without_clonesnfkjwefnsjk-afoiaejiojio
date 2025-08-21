//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to parse a C syntax statement
void parse_statement(char *str) {
  // Statement buffer
  char buffer[100];
  int i = 0;

  // Tokenize the statement
  while (str[i] != '\0') {
    if (str[i] == ' ' || str[i] == '\t') {
      // Ignore whitespace
      i++;
      continue;
    }

    // Check for keywords
    if (strchr("if else switch case", str[i]) != NULL) {
      // Keyword found, check for correct syntax
      if (i + 1 < strlen(str) && str[i + 1] == '(') {
        // If keyword followed by '(', then it's a function call
        printf("Found function call: %s\n", str + i);
      } else {
        // If keyword not followed by '(', then it's a keyword
        printf("Found keyword: %s\n", str + i);
      }
      i++;
      continue;
    }

    // Check for identifiers
    if (isalpha(str[i])) {
      // Identifier found, check for correct syntax
      do {
        i++;
      } while (isalnum(str[i]) || str[i] == '_');

      // If identifier is followed by '(', then it's a function call
      if (i + 1 < strlen(str) && str[i + 1] == '(') {
        printf("Found function call: %s\n", str + i);
      } else {
        // If identifier not followed by '(', then it's a variable
        printf("Found variable: %s\n", str + i);
      }
    }
  }
}

int main() {
  char str[] = "if (x > 0) { y = 10; } else if (x == 0) { y = 20; } else { y = 30; }";

  parse_statement(str);

  return 0;
}