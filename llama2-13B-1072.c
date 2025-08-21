//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: recursive
#include <stdio.h>
#include <string.h>

// Function to parse the input string
void parse_expr(char *str) {
  // Special case: empty string
  if (*str == '\0') {
    printf("Empty expression\n");
    return;
  }

  // Parse the first term
  char first_term = *str++;
  if (first_term == '(') {
    // Recursively parse the first term
    parse_expr(str);
    str++;
  } else {
    // Parse the first factor
    parse_factor(str);
  }

  // Parse the expression
  while (*str != '\0' && *str != ')') {
    // Parse the next term
    char next_term = *str++;
    if (next_term == '+') {
      // Parse the next term
      parse_expr(str);
      str++;
    } else if (next_term == '-') {
      // Parse the next term
      parse_expr(str);
      str++;
    } else if (next_term == '*') {
      // Parse the next factor
      parse_factor(str);
    } else if (next_term == '/') {
      // Parse the next factor
      parse_factor(str);
    } else {
      // Unexpected character
      printf("Unexpected character %c\n", next_term);
      return;
    }
  }

  // Check for missing )
  if (*str == '\0') {
    printf("Missing )\n");
  }
}

// Function to parse the first term
void parse_term(char *str) {
  // Special case: empty string
  if (*str == '\0') {
    printf("Empty term\n");
    return;
  }

  // Parse the first factor
  parse_factor(str);
}

// Function to parse the first factor
void parse_factor(char *str) {
  // Special case: number
  if (*str == '0' || *str == '1' || *str == '2' || *str == '3' ||
      *str == '4' || *str == '5' || *str == '6' || *str == '7' ||
      *str == '8' || *str == '9') {
    printf("Number: %c\n", *str);
    return;
  }

  // Parse the variable
  if (*str == 'a' || *str == 'A') {
    printf("Variable: a\n");
    return;
  } else if (*str == 'b' || *str == 'B') {
    printf("Variable: b\n");
    return;
  } else if (*str == 'c' || *str == 'C') {
    printf("Variable: c\n");
    return;
  }

  // Unexpected character
  printf("Unexpected character %c\n", *str);
}

int main() {
  char str[] = "((2+3)*4)/(5-1)";
  parse_expr(str);
  return 0;
}