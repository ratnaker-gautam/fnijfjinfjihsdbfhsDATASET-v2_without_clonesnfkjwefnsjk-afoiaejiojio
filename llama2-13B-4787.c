//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: recursive
#include <stdio.h>
#include <string.h>

// Function to parse an expression
void parse_expr(char *expr) {
  // Check if the expression is empty
  if (*expr == '\0') {
    printf("Expression is empty\n");
    return;
  }

  // Parse the expression recursively
  if (*expr == '+' || *expr == '-') {
    // Parse the first term
    parse_expr(expr + 1);

    // Parse the second term
    parse_expr(expr + 2);

    // Perform the operation
    if (*expr == '+') {
      printf("Adding %s and %s...\n", expr + 1, expr + 2);
    } else {
      printf("Subtracting %s from %s...\n", expr + 1, expr + 2);
    }

    // Recursively parse the result
    parse_expr(expr + 1);
    parse_expr(expr + 2);
  } else if (*expr == '*' || *expr == '/') {
    // Parse the first factor
    parse_expr(expr + 1);

    // Parse the second factor
    parse_expr(expr + 2);

    // Perform the operation
    if (*expr == '*') {
      printf("Multiplying %s by %s...\n", expr + 1, expr + 2);
    } else {
      printf("Dividing %s by %s...\n", expr + 1, expr + 2);
    }

    // Recursively parse the result
    parse_expr(expr + 1);
    parse_expr(expr + 2);
  } else {
    // Parse a variable or number
    printf("%s is %d\n", expr, atoi(expr));
  }
}

int main() {
  char expr[] = "2 * (3 + 4) / 2";

  // Parse the expression
  parse_expr(expr);

  return 0;
}